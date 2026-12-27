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

extern "C" u32 __h18_call_0016c98c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c98c"); // 0x0016c98c
extern "C" u32 __h18_call_0016d6a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d6a0"); // 0x0016d6a0
extern "C" u32 __h18_call_0016d8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d8b8"); // 0x0016d8b8
extern "C" u32 __h18_call_0016d7ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d7ac"); // 0x0016d7ac
extern "C" u32 __h18_call_0016d9c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d9c4"); // 0x0016d9c4
extern "C" u32 __h18_call_00172d44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172d44"); // 0x00172d44
extern "C" u32 __h18_call_00173808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173808"); // 0x00173808
extern "C" u32 __h18_call_00173170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173170"); // 0x00173170
extern "C" u32 __h18_call_00172f8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172f8c"); // 0x00172f8c
extern "C" u32 __h18_call_00173b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173b7c"); // 0x00173b7c
extern "C" u32 __h18_call_00173380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173380"); // 0x00173380
extern "C" u32 __h18_call_00172a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172a90"); // 0x00172a90
extern "C" u32 __h18_call_001735d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001735d8"); // 0x001735d8
extern "C" u32 __h18_call_001736e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001736e4"); // 0x001736e4
extern "C" u32 __h18_call_0017393c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017393c"); // 0x0017393c
extern "C" u32 __h18_call_00173a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173a48"); // 0x00173a48
extern "C" u32 __h18_call_00173ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173ca0"); // 0x00173ca0
extern "C" u32 __h18_call_00173eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173eb8"); // 0x00173eb8
extern "C" u32 __h18_call_00173dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173dac"); // 0x00173dac
extern "C" u32 __h18_call_00173fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173fc4"); // 0x00173fc4
extern "C" u32 __h18_call_00179344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179344"); // 0x00179344
extern "C" u32 __h18_call_00179e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179e08"); // 0x00179e08
extern "C" u32 __h18_call_00179770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179770"); // 0x00179770
extern "C" u32 __h18_call_0017958c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017958c"); // 0x0017958c
extern "C" u32 __h18_call_0017a17c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a17c"); // 0x0017a17c
extern "C" u32 __h18_call_00179980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179980"); // 0x00179980
extern "C" u32 __h18_call_00179090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179090"); // 0x00179090
extern "C" u32 __h18_call_00179bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179bd8"); // 0x00179bd8
extern "C" u32 __h18_call_00179ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179ce4"); // 0x00179ce4
extern "C" u32 __h18_call_00179f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179f3c"); // 0x00179f3c
extern "C" u32 __h18_call_0017a048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a048"); // 0x0017a048
extern "C" u32 __h18_call_0017a2a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a2a0"); // 0x0017a2a0
extern "C" u32 __h18_call_0017a4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a4b8"); // 0x0017a4b8
extern "C" u32 __h18_call_0017a3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a3ac"); // 0x0017a3ac
extern "C" u32 __h18_call_0017a5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a5c4"); // 0x0017a5c4
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_00158fd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158fd4"); // 0x00158fd4


extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350"); // 0x002ac350
extern "C" u32 __h18_call_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384"); // 0x002ac384
extern "C" u32 __h18_call_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac3b8"); // 0x002ac3b8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c


extern "C" u32 __h18_call_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300"); // 0x00287300
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54


extern "C" u32 __h18_call_0012f4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f4c0"); // 0x0012f4c0
extern "C" u32 __h18_call_0012f954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f954"); // 0x0012f954
extern "C" u32 __h18_call_001310e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001310e4"); // 0x001310e4
extern "C" u32 __h18_call_001419bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001419bc"); // 0x001419bc
extern "C" u32 __h18_call_0015c514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c514"); // 0x0015c514
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_002992d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002992d8"); // 0x002992d8
extern "C" u32 __h18_call_002a2268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2268"); // 0x002a2268
extern "C" u32 __h18_call_002c3b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b88"); // 0x002c3b88
extern "C" u32 __h18_call_002c3b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b98"); // 0x002c3b98
extern "C" u32 __h18_call_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c"); // 0x002c423c


extern "C" u32 __h18_call_00145e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00145e9c"); // 0x00145e9c
extern "C" u32 __h18_call_00146284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00146284"); // 0x00146284
extern "C" u32 __h18_call_0014636c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014636c"); // 0x0014636c
extern "C" u32 __h18_call_001559a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001559a0"); // 0x001559a0
extern "C" u32 __h18_call_002b5d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5d70"); // 0x002b5d70
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30


extern "C" u32 __h18_call_00147300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147300"); // 0x00147300
extern "C" u32 __h18_call_0015d944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d944"); // 0x0015d944
extern "C" u32 __h18_call_0015dadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dadc"); // 0x0015dadc
extern "C" u32 __h18_call_001db4b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001db4b0"); // 0x001db4b0
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4


extern "C" u32 __h18_call_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138f5c"); // 0x00138f5c
extern "C" u32 __h18_call_0015d298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015d298"); // 0x0015d298
extern "C" u32 __h18_call_0015d44c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d44c"); // 0x0015d44c
extern "C" u32 __h18_call_0015d4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d4ec"); // 0x0015d4ec
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628


extern "C" u32 __h18_call_001464f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001464f8"); // 0x001464f8
extern "C" u32 __h18_call_001465d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001465d8"); // 0x001465d8
extern "C" u32 __h18_call_002a8898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8898"); // 0x002a8898
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00


extern "C" u32 __h18_call_0011a0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011a0d8"); // 0x0011a0d8
extern "C" u32 __h18_call_0014c3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c3ac"); // 0x0014c3ac
extern "C" u32 __h18_call_00150c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_00150c30"); // 0x00150c30
extern "C" u32 __h18_call_001521b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001521b0"); // 0x001521b0
extern "C" u32 __h18_call_001521d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001521d8"); // 0x001521d8
extern "C" u32 __h18_call_00159ec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00159ec0"); // 0x00159ec0
extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_00200b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00200b1c"); // 0x00200b1c
extern "C" u32 __h18_call_00254a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254a64"); // 0x00254a64
extern "C" u32 __h18_call_00288380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288380"); // 0x00288380
extern "C" u32 __h18_call_002a4db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4db0"); // 0x002a4db0
extern "C" u32 __h18_call_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7c04"); // 0x002a7c04
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002a88b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a88b0"); // 0x002a88b0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aac10"); // 0x002aac10
extern "C" u32 __h18_call_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac864"); // 0x002ac864
extern "C" u32 __h18_call_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac880"); // 0x002ac880
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bd3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd3fc"); // 0x002bd3fc
extern "C" u32 __h18_call_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd9ec"); // 0x002bd9ec
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b88"); // 0x002c3b88
extern "C" u32 __h18_call_002c3b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b98"); // 0x002c3b98
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_001393e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001393e0"); // 0x001393e0
extern "C" u32 __h18_call_001397b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001397b0"); // 0x001397b0
extern "C" u32 __h18_call_00282c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282c44"); // 0x00282c44
extern "C" u32 __h18_call_002918c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002918c4"); // 0x002918c4
extern "C" u32 __h18_call_002ade34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ade34"); // 0x002ade34
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002bb9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb9c8"); // 0x002bb9c8
extern "C" u32 __h18_call_002bba04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bba04"); // 0x002bba04



extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae3f0
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0025687c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025687c
extern "C" u32 camp_func_00288380(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00288380
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002aa224(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aa224
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_002c1830(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1830
extern "C" u32 engine_func_0010d1a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010d1a8
extern "C" u32 engine_func_00128ec0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128ec0
extern "C" u32 engine_func_00128f34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128f34
extern "C" u32 engine_func_00128f44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128f44
extern "C" u32 engine_func_00128f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128f58
extern "C" u32 engine_func_00129404(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00129404
extern "C" u32 engine_func_00130340(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00130340
extern "C" u32 engine_func_00130dcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00130dcc
extern "C" u32 engine_func_00130dd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00130dd8
extern "C" u32 engine_func_00132a20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132a20
extern "C" u32 engine_func_00132a60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132a60
extern "C" u32 engine_func_00132aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132aa0
extern "C" u32 engine_func_00132ad8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132ad8
extern "C" u32 engine_func_0013a5dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013a5dc
extern "C" u32 engine_func_0014d448(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d448
extern "C" u32 engine_func_001555e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001555e4
extern "C" u32 engine_func_001564f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001564f8
extern "C" u32 engine_func_0015e600(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015e600
extern "C" u32 engine_func_002946f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002946f4
extern "C" u32 engine_func_00294a64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00294a64
extern "C" u32 engine_func_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a13d0
extern "C" u32 engine_func_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aa7f4
extern "C" u32 engine_func_002aac10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aac10
extern "C" u32 engine_func_002ac864(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ac864
extern "C" u32 engine_func_002ac880(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ac880
extern "C" u32 engine_func_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aca0c
extern "C" u32 engine_func_002b4fe4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4fe4
extern "C" u32 engine_func_002bd3fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd3fc
extern "C" u32 engine_func_002bd448(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd448
extern "C" u32 engine_func_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdc08
extern "C" u32 engine_func_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00d4
extern "C" u32 engine_func_002c0110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0110
extern "C" u32 engine_func_002c3290(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3290
extern "C" u32 engine_func_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b48
extern "C" u32 engine_func_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3c18
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_00343e90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343e90
extern "C" u32 func_0010f464(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f464
extern "C" u32 func_0011c5e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011c5e0
extern "C" u32 func_0011c71c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011c71c
extern "C" u32 func_00128574(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128574
extern "C" u32 func_0014bf04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014bf04
extern "C" u32 func_00152224(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152224
extern "C" u32 func_00152688(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152688
extern "C" u32 func_00152694(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152694
extern "C" u32 func_00284a98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00284a98
extern "C" u32 func_0029226c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029226c
extern "C" u32 func_002af060(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af060
extern "C" u32 func_002bfc88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bfc88
extern "C" u32 func_002bfcb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bfcb4
extern "C" u32 func_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00e8
extern "C" u32 script_vm_func_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b48dc
extern "C" u32 ui_func_00126444(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126444
extern "C" u32 ui_func_0014c7a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c7a0
extern "C" u32 ui_func_0014c87c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c87c
extern "C" u32 ui_func_002b2530(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2530
extern "C" u32 ui_func_002b74a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b74a0
extern "C" u32 ui_func_002b74b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b74b4
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c17d4
extern "C" u32 ui_func_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3ba8
extern "C" u32 ui_func_002c5188(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5188
extern "C" u32 ui_func_002c5218(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5218
extern "C" u32 ui_func_002c540c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c540c
extern "C" u32 ui_func_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f58


// Batch 30 A: raw ARM/Thumb encodings with explicit bounded return/data tails.

// DECOMP_FUNC(0x0016d4e8, 148)
extern "C" u32 __h18_lift_0016d4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d4e8");
extern "C" u32 __h18_lift_0016d4e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d6a0(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_0016d6a0(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d8b8(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0016d8b8(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0016d60c, 148)
extern "C" u32 __h18_lift_0016d60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d60c");
extern "C" u32 __h18_lift_0016d60c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d7ac(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_0016d7ac(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d9c4(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0016d9c4(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00172ea4, 148)
extern "C" u32 __h18_lift_00172ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172ea4");
extern "C" u32 __h18_lift_00172ea4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173808(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_00173808(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173170(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_00173170(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001730dc, 148)
extern "C" u32 __h18_lift_001730dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001730dc");
extern "C" u32 __h18_lift_001730dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173b7c(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_00173b7c(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173380(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_00173380(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173420, 148)
extern "C" u32 __h18_lift_00173420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173420");
extern "C" u32 __h18_lift_00173420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_001735d8(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_001735d8(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173808(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_00173808(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173544, 148)
extern "C" u32 __h18_lift_00173544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173544");
extern "C" u32 __h18_lift_00173544(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_001736e4(r0, r1, r2, r3);
    r11 = (r11) + (0x200u);
    r0 = __h18_call_001736e4(r0, r1, r2, r3);
    r11 = (r11) - (0x200u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017393c(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_0017393c(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173774, 148)
extern "C" u32 __h18_lift_00173774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173774");
extern "C" u32 __h18_lift_00173774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017393c(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_0017393c(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173b7c(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_00173b7c(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001738a8, 148)
extern "C" u32 __h18_lift_001738a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001738a8");
extern "C" u32 __h18_lift_001738a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173a48(r0, r1, r2, r3);
    r11 = (r11) + (0x200u);
    r0 = __h18_call_00173a48(r0, r1, r2, r3);
    r11 = (r11) - (0x200u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173ca0(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_00173ca0(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173ae8, 148)
extern "C" u32 __h18_lift_00173ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173ae8");
extern "C" u32 __h18_lift_00173ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173ca0(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_00173ca0(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173eb8(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_00173eb8(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173c0c, 148)
extern "C" u32 __h18_lift_00173c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173c0c");
extern "C" u32 __h18_lift_00173c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173dac(r0, r1, r2, r3);
    r11 = (r11) + (0x200u);
    r0 = __h18_call_00173dac(r0, r1, r2, r3);
    r11 = (r11) - (0x200u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173fc4(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_00173fc4(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001794a4, 148)
extern "C" u32 __h18_lift_001794a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001794a4");
extern "C" u32 __h18_lift_001794a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179e08(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_00179e08(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179770(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_00179770(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001796dc, 148)
extern "C" u32 __h18_lift_001796dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001796dc");
extern "C" u32 __h18_lift_001796dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a17c(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_0017a17c(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179980(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_00179980(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179a20, 148)
extern "C" u32 __h18_lift_00179a20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a20");
extern "C" u32 __h18_lift_00179a20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179bd8(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_00179bd8(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179e08(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_00179e08(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179b44, 148)
extern "C" u32 __h18_lift_00179b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179b44");
extern "C" u32 __h18_lift_00179b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179ce4(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_00179ce4(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179f3c(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_00179f3c(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179d74, 148)
extern "C" u32 __h18_lift_00179d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179d74");
extern "C" u32 __h18_lift_00179d74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179f3c(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_00179f3c(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a17c(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0017a17c(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179ea8, 148)
extern "C" u32 __h18_lift_00179ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179ea8");
extern "C" u32 __h18_lift_00179ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a048(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_0017a048(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a2a0(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0017a2a0(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017a0e8, 148)
extern "C" u32 __h18_lift_0017a0e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a0e8");
extern "C" u32 __h18_lift_0017a0e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a2a0(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_0017a2a0(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a4b8(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0017a4b8(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017a20c, 148)
extern "C" u32 __h18_lift_0017a20c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a20c");
extern "C" u32 __h18_lift_0017a20c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a3ac(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_0017a3ac(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a5c4(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0017a5c4(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e446c, 152)
extern "C" u32 __h18_lift_001e446c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e446c");
extern "C" u32 __h18_lift_001e446c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4bf89cu;
    r1 = 0x1c00u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = 0x0u;
    r12 = _cfg_rd32((r1 + r3));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e44f4; }
L_001e4488:;
    r1 = ((r2 << 3u)) - (r2);
    r1 = (r3) + ((r1 << 2u));
    r4 = _cfg_rd16s((r1 + 0x1au));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001e44e8; }
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_001e44e8; }
    s[2] = _cfg_rd32((r1 + 0x8u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[2] = _cfg_rd32((r1 + 0xcu)); }
    if (N == V) { _cfg_vcmp_f(s[2], s[0], N, Z, C, V); }
    if (N == V) { /* vmrs apsr_nzcv, fpscr */ }
    if (N != V) { goto L_001e44e8; }
    s[2] = _cfg_rd32((r1 + 0x14u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_001e44e8; }
    r0 = _cfg_rd16s((r1 + 0x18u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_001e44e8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001e4488; }
L_001e44f4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = (~(0x0u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f643c, 152)
extern "C" u32 camp_func_001f643c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r6);
    r0 = camp_func_00288380(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r7);
    r0 = camp_func_00288380(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_001f64c0; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001f64c0; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001f64c0; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001f64c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010d370, 156)
extern "C" u32 __h18_lift_0010d370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010d370");
extern "C" u32 __h18_lift_0010d370(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e1f68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    sp = (sp) - (0x8u);
    r2 = 0x0u;
    if (C) { goto L_0010d3a0; }
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x274u);
    r3 = _cfg_rd8((r0 + 0xeu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d3ac; }
L_0010d3a0:;
    sp = (sp) + (0x8u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0010d3ac:;
    r3 = 0x1u;
    r4 = 0x40u;
    _cfg_wr8((r0 + 0xeu), r3);
    _cfg_wr8((r0 + 0xdu), r4);
    r12 = (~(0x0u));
    r0 = (r1) + (0x600u);
    _cfg_wr32((sp + 0x4u), r12);
    _cfg_wr32(sp, r12);
    r12 = _cfg_rd8((r0 + 0x82u));
    r1 = sp;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d3e8; }
    r12 = 0x0u;
    r2 = 0x1u;
    _cfg_wr32(sp, r12);
L_0010d3e8:;
    r0 = _cfg_rd8((r0 + 0x92u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + (r2 << 2u)), r3); }
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0011a0d8(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
// DECOMP_FUNC(0x001eb2ac, 156)
extern "C" u32 __h18_lift_001eb2ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001eb2ac");
extern "C" u32 __h18_lift_001eb2ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r6 = 0x44e128u;
    r1 = 0x4c5634u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001eb2f0; }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { r0 = ((r0 << 4u)) - (r0); }
    if (C) { r0 = 0x0u; }
    if (!C) { r0 = (r1) + ((r0 << 3u)); }
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001eb334; }
    goto L_001eb32c;
L_001eb2f0:;
    r3 = _cfg_rd8((r1 + 0x1e4u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r3 = (r3) | (0x4u); }
    if (Z) { goto L_001eb308; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r3 = 0x5u; }
L_001eb308:;
    s[0] = 0x3f34fdf4u;
    r2 = _cfg_rd8((r1 + 0x1e5u));
    r1 = r5;
    s[1] = s[0];
    r0 = r4;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    if (Z) { goto L_001eb334; }
L_001eb32c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001eb334:;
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


// DECOMP_FUNC(0x001086f8, 160)
extern "C" u32 ui_func_001086f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r4 = r0;
    r1 = (r0) + (0xe00u);
    _cfg_wr8((r0 + 0xee5u), r2);
    r0 = _cfg_rd8((r0 + 0xedcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r1 + 0xddu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00108750; }
    r0 = _cfg_rd32((r4 + 0xfdcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108750; }
    r1 = _cfg_rd8((r4 + 0xfd8u));
    r0 = (r4) + (0xf00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010874c; }
    r0 = _cfg_rd8((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108754; }
L_0010874c:;
    r0 = 0x0u;
L_00108750:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00108754:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xf20u));
    r1 = 0x200u;
    r0 = 0x0u;
    _cfg_wr32((r2 + 0x14u), r1);
    r2 = _cfg_rd32((r4 + 0xf20u));
    _cfg_wr32((r2 + 0x18u), r1);
    r1 = _cfg_rd32((r4 + 0xf20u));
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xee4u), r0);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xee5u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001092ec, 160)
extern "C" u32 ui_func_001092ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00109314; }
    r0 = _cfg_rd8((r0 + 0x2bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010931c; }
L_00109314:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0010931c:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x200u;
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x0u;
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xf2au), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r0;
    r0 = func_002bfc88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    r2 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xf2bu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011a0d8, 160)
extern "C" u32 engine_func_0011a0d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r6 = r1;
    r5 = 0x4e2f68u;
    r8 = 0x40u;
    r7 = 0x0u;
    if (Z) { goto L_0011a128; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (C) { goto L_0011a128; }
    r1 = (r5) - (0x1000u);
    r4 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd32((r4 + 0x674u));
    r4 = (r4 + 0x674u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = engine_func_002bdc08(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr8((r4 + 0xdu), r8);
    _cfg_wr8((r4 + 0xcu), r7);
    _cfg_wr32((r5 + 0x210u), r4);
    goto L_0011a12c;
L_0011a128:;
    _cfg_wr32((r5 + 0x210u), r7);
L_0011a12c:;
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_0011a168; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (C) { goto L_0011a168; }
    r0 = 0x4e1f68u;
    r4 = (r0) + ((r6 << 4u));
    r0 = _cfg_rd32((r4 + 0x674u));
    r4 = (r4 + 0x674u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = engine_func_002bdc08(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr8((r4 + 0xdu), r8);
    _cfg_wr8((r4 + 0xcu), r7);
    _cfg_wr32((r5 + 0x214u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0011a168:;
    _cfg_wr32((r5 + 0x214u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed720, 160)
extern "C" u32 func_001ed720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed7ac; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { goto L_001ed754; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001ed7ac; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001ed764; }
    goto L_001ed770;
L_001ed754:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001ed7ac; }
    goto L_001ed770;
L_001ed764:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_001ed7ac; }
L_001ed770:;
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001ed798; }
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001ed7b4; }
L_001ed798:;
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001ed7b4; }
L_001ed7ac:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001ed7b4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ffa08, 160)
extern "C" u32 __h18_lift_001ffa08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ffa08");
extern "C" u32 __h18_lift_001ffa08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r0 = _cfg_rd32(r0);
    r2 = r1;
    r6 = r3;
    r3 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_001ffa60; }
    r0 = _cfg_rd32(r4);
    r3 = r6;
    r2 = r5;
    r1 = sp;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
L_001ffa60:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r1 = r0;
    r0 = 0x4e2f68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x204u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001ffa9c; }
    r2 = _cfg_rd32((r0 + 0x44u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { r1 = r2; }
    r0 = __h18_call_002bd3fc(r0, r1, r2, r3);
    r2 = 0x1u;
L_001ffa9c:;
    r0 = r2;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b481c, 164)
extern "C" u32 engine_func_001b481c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1c0u;
    r5 = 0x447e88u;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = engine_func_00294a64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x198u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b485c; }
    goto L_001b4898;
L_001b484c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_001b4860; }
L_001b485c:;
    r3 = 0x1c0u;
L_001b4860:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) & (0xffu);
    r2 = (r0) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x194u));
    r2 = _cfg_rd32((r2 + 0x19cu));
    r0 = engine_func_00343e90(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001b484c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001b4888:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_001b489c; }
L_001b4898:;
    r2 = 0x1c0u;
L_001b489c:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) & (0xffu);
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = engine_func_002946f4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001b4888; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f4ac4, 164)
extern "C" u32 engine_func_001f4ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43da10u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f4b54; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f4b5c; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f4b5c; }
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f4b54; }
    r1 = 0x1u;
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0xcu), r1);
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f4b48; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f4b44; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001f4b44:;
    _cfg_wr32((r4 + 0x18u), r6);
L_001f4b48:;
    r0 = _cfg_rd32(r5);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_001f4b54:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001f4b5c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108798, 168)
extern "C" u32 ui_func_00108798(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xee6u), r0);
    r0 = func_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001087f4; }
    r1 = _cfg_rd8((r4 + 0xedcu));
    r0 = (r4) + (0xe00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001087f4; }
    r0 = _cfg_rd8((r0 + 0xddu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xfdcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001087f8; }
    r1 = _cfg_rd8((r4 + 0xfd8u));
    r0 = (r4) + (0xf00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x28u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001087fc; }
L_001087f4:;
    r0 = 0x0u;
L_001087f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001087fc:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xf24u));
    r1 = 0x200u;
    r0 = 0x0u;
    _cfg_wr32((r2 + 0x14u), r1);
    r2 = _cfg_rd32((r4 + 0xf24u));
    _cfg_wr32((r2 + 0x18u), r1);
    r1 = _cfg_rd32((r4 + 0xf24u));
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xee4u), r0);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xee6u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010e924, 168)
extern "C" u32 __h18_lift_0010e924(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0010e924");
extern "C" u32 __h18_lift_0010e924(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x4e3138u;
    s[2] = _cfg_rd32(sp);
    s[1] = 0x0u;
    if (Z) { goto L_0010e990; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    r12 = _cfg_rd8((r0 + 0x18u));
    _cfg_wr32(r0, s[0]);
    r12 = (r12) | (0x1u);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_wr8((r0 + 0x18u), r12);
    if (Z || (N != V)) { s[0] = s[1]; }
    r12 = s[0];
    _cfg_wr32(r0, s[0]);
    (void)_cfg_sub_f(r12, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f800000u; }
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = 0x4e3154u;
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x10u), s[2]);
    _cfg_wr32((r0 + 0x8u), r2);
    r1 = _cfg_rd8((r1 + 0x17u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { goto L_0010e9b4; }
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0010e990:;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr8((r0 + 0x19u), r1);
    _cfg_wr8((r0 + 0x18u), r1);
L_0010e9b4:;
    _cfg_wr8((r0 + 0x1au), r1);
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

// DECOMP_FUNC(0x001215ec, 168)
extern "C" u32 engine_func_001215ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r5 = r2;
    r0 = (r0) + (0x12cu);
    r0 = engine_func_00132a60(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r4) + (0x12cu);
    r0 = engine_func_00132a20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    r6 = r0;
    if (C && !Z) { goto L_00121668; }
    r2 = 0x0u;
    r1 = r8;
    r0 = (r4) + (0x10cu);
    r0 = engine_func_00130340(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = (r4) + (0x100u);
    if (Z) { goto L_00121670; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = sp;
    r2 = r6;
    r1 = r7;
    r0 = (r4) + (0x10cu);
    r0 = engine_func_002b4fe4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121670; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00121680; }
L_00121668:;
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
L_00121670:;
    r0 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r4 + 0x170u), r0);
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
L_00121680:;
    r1 = r7;
    r0 = (r4) + (0x12cu);
    r0 = engine_func_00130dcc(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x00140910, 168)
extern "C" u32 engine_func_00140910(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0x0u;
    r1 = r0;
    r5 = r0;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r5);
    }
    r1 = 0x194u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x14u), s[0]);
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x1b0u), r5);
    r0 = (r4) + (0x18u);
    _cfg_wr32((r4 + 0x1acu), r5);
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x1b4u), r5);
    _cfg_wr32((r4 + 0x1c4u), r5);
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0x1ccu), r1);
    r1 = (r4) + (0x1d4u);
    _cfg_wr32((r4 + 0x1c8u), r5);
    _cfg_wr32((r4 + 0x1d4u), r1);
    _cfg_wr32((r4 + 0x1d0u), r5);
    _cfg_wr32((r4 + 0x1d8u), r1);
    r1 = (r4) + (0x1e0u);
    _cfg_wr32((r4 + 0x1e0u), r1);
    _cfg_wr32((r4 + 0x1dcu), r5);
    _cfg_wr32((r4 + 0x1e4u), r1);
    _cfg_wr32((r4 + 0x1f0u), r5);
    _cfg_wr8((r4 + 0x1f4u), r5);
    _cfg_wr8((r4 + 0x1f5u), r5);
    _cfg_wr8((r4 + 0x1f6u), r5);
    _cfg_wr8((r4 + 0x1f7u), r5);
    _cfg_wr32((r4 + 0x1f8u), r5);
    _cfg_wr32((r4 + 0x1fcu), r5);
    _cfg_wr32((r4 + 0x200u), r5);
    r0 = r4;
    _cfg_wr32((r4 + 0x204u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146450, 168)
extern "C" u32 __h18_lift_00146450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146450");
extern "C" u32 __h18_lift_00146450(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x8u);
    r0 = r0;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r4 = _cfg_sub_f(r3, 0x0u, N, Z, C, V);
    sp = (sp) - (0xcu);
    r8 = r0;
    r9 = 0xe0e046c1u;
    r7 = r2;
    if (N != V) { goto L_001464d4; }
    r1 = _cfg_rd32((r8 + 0xcu));
    r0 = _cfg_rd32((r8 + 0x10u));
    r1 = _cfg_sub_f(r7, r1, N, Z, C, V);
    { u32 _sa = (r4), _sb = (r0), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (N != V) { goto L_001464e0; }
    r0 = _cfg_rd32(r8);
    r1 = (r0) & ~(0x1u);
    r0 = sp;
    r0 = __h18_call_002a88b0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_001464b4; }
    r5 = _cfg_rd32((sp + 0x4u));
    r6 = _cfg_rd32(sp);
    _cfg_wr32((r8 + 0x10u), r5);
    _cfg_wr32((r8 + 0xcu), r6);
    goto L_001464c0;
L_001464b4:;
    r1 = 0x0u;
    _cfg_wr32((r8 + 0xcu), r1);
    _cfg_wr32((r8 + 0x10u), r1);
L_001464c0:;
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_001464d8; }
    r0 = _cfg_sub_f(r6, r7, N, Z, C, V);
    { u32 _sa = (r5), _sb = (r4), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (N == V) { goto L_001464e0; }
L_001464d4:;
    r0 = r9;
L_001464d8:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_001464e0:;
    _cfg_wr32((r8 + 0x4u), r7);
    r8 = (r8 + 0x4u);
    r0 = 0x0u;
    _cfg_wr32((r8 + 0x4u), r4);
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

// DECOMP_FUNC(0x001035e0, 172)
extern "C" u32 ui_func_001035e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103610; }
    r0 = ui_func_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00103610; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = engine_func_0010d1a8(r0, r1, r2, r3); }
L_00103610:;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = engine_func_002c3c18(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = ui_func_002c5218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00103644; }
    r0 = ui_func_002c5218(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002c5188(r0, r1, r2, r3);
L_00103644:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a33c, 172)
extern "C" u32 ui_func_0010a33c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0010a370; }
    r1 = _cfg_rd8((r0 + 0x63u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010a370; }
    r0 = _cfg_rd8((r0 + 0x99u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a378; }
L_0010a370:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0010a378:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x200u;
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x0u;
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xf62u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r0;
    r0 = func_002bfc88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    r2 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xf63u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010efb4, 172)
extern "C" u32 camp_func_0010efb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f048; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f048; }
    r0 = 0x6u;
    r0 = ui_func_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f048; }
    r1 = 0x2u;
    r0 = 0xau;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f048; }
    r0 = 0x49381cu;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f048; }
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0xa34u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0010f050; }
    r1 = 0x1u;
    r0 = r1;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010f050; }
L_0010f048:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0010f050:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011913c, 172)
extern "C" u32 battle_func_0011913c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = 0x43dfc0u;
    r6 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r8 = 0x0u; }
    if (!Z) { r4 = 0x1u; }
    if (Z) { goto L_001191dc; }
L_00119160:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x630u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001191cc; }
    r0 = _cfg_rd32((r5 + 0x630u));
    r0 = ui_func_002b74b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x630u));
    if (!Z) { goto L_001191c4; }
    r1 = 0x1u;
    r0 = ui_func_002b74a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x604u));
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x630u));
    if (!C || Z) { r1 = 0x2u; }
    r0 = ui_func_00126444(r0, r1, r2, r3);
    r0 = (r0) & (0xffu);
    /* nop */
    r0 = engine_func_002c0110(r0, r1, r2, r3);
    r8 = 0x1u;
    /* nop */
    goto L_001191cc;
L_001191c4:;
    r1 = 0x0u;
    r0 = ui_func_002b74a0(r0, r1, r2, r3);
L_001191cc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00119160; }
    r0 = r8;
L_001191dc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00144200, 172)
extern "C" u32 __h18_lift_00144200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144200");
extern "C" u32 __h18_lift_00144200(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32(r4, r1);
    _cfg_wr32((r4 + 0x20u), r2);
    r1 = (r4) + (0x2cu);
    _cfg_wr32((r4 + 0x28u), r0);
L_00144220:;
    r2 = _cfg_rd32(r1);
    _cfg_wr32(r1, r0); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00144220; }
    r1 = 0x0u;
    r0 = (r4) + (0x30u);
L_00144238:;
    r2 = _cfg_rd32(r0);
    _cfg_wr32(r0, r1); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00144238; }
    r5 = 0x7fffu;
    r1 = 0x0u;
    r0 = (r4) + (0x4u);
    r2 = r5;
    r0 = __h18_call_001465d8(r0, r1, r2, r3);
    r2 = r5;
    r1 = 0x0u;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_001465d8(r0, r1, r2, r3);
    r0 = (r4) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3b00(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0019dc34, 172)
extern "C" u32 script_vm_func_0019dc34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44cda0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r0 = 0x0u;
    r1 = _cfg_rd32(r2);
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0019dc90; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    r12 = 0x0u;
    r3 = 0x1u;
    if (Z) { goto L_0019dc98; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0019dc90; }
    r5 = _cfg_rd32((r1 + 0x4u));
    r4 = (r1) + (0x10u);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1eu, N, Z, C, V);
    _cfg_wr32((r1 + 0x4u), r5);
    if (Z || (N != V)) { goto L_0019dc90; }
    _cfg_wr8(r4, r12);
    r1 = _cfg_rd32(r2);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
L_0019dc90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0019dc98:;
    r4 = _cfg_rd32((r1 + 0x4u));
    r2 = (r1) + (0x10u);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x28u, N, Z, C, V);
    _cfg_wr32((r1 + 0x4u), r4);
    if (Z) { _cfg_wr32((r2 + 0x14u), r3); }
    if (Z) { _cfg_wr8((r2 + 0x18u), r3); }
    r4 = _cfg_rd8((r1 + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019dc90; }
    r5 = 0x2u;
    _cfg_wr32((r2 + 0x14u), r5);
    r4 = 0x3u;
    _cfg_wr8((r2 + 0x18u), r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f060, 176)
extern "C" u32 camp_func_0010f060(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f0f8; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f0f8; }
    r1 = 0x2u;
    r0 = 0x6u;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f0f8; }
    r1 = 0x2u;
    r0 = 0xau;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f0f8; }
    r0 = 0x49381cu;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f0f8; }
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0xa34u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0010f100; }
    r1 = 0x1u;
    r0 = r1;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010f100; }
L_0010f0f8:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0010f100:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121694, 176)
extern "C" u32 engine_func_00121694(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r5 = r2;
    r8 = r1;
    r0 = (r0) + (0x12cu);
    r0 = engine_func_00132ad8(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x12cu);
    r0 = engine_func_00132aa0(r0, r1, r2, r3);
    (void)_cfg_add_f(r7, 0x1u, N, Z, C, V);
    r6 = r0;
    if (Z) { goto L_00121718; }
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_00121718; }
    r2 = 0x0u;
    r1 = r7;
    r0 = (r4) + (0x10cu);
    r0 = engine_func_00130340(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = (r4) + (0x100u);
    if (Z) { goto L_00121720; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = sp;
    r2 = r6;
    r1 = r8;
    r0 = (r4) + (0x10cu);
    r0 = engine_func_002b4fe4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121720; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00121730; }
L_00121718:;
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
L_00121720:;
    r0 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r4 + 0x170u), r0);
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
L_00121730:;
    r1 = r8;
    r0 = (r4) + (0x12cu);
    r0 = engine_func_00130dd8(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x001dbaa0, 180)
extern "C" u32 __h18_lift_001dbaa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001dbaa0");
extern "C" u32 __h18_lift_001dbaa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3cf4u;
    r2 = (r0 >> 20u);
    r3 = 0x0u;
    r12 = _cfg_rd32(r1);
    r1 = (r0 << 12u);
    r0 = _cfg_rd32((r12 + (r2 << 3u)));
    r1 = (r1 >> 12u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbadc; }
L_001dbac4:;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_001dbae0; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001dbac4; }
L_001dbadc:;
    r0 = r3;
L_001dbae0:;
    r2 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbb2c; }
    r1 = _cfg_rd32((r2 + 0x58u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x5cu)); }
    if (Z) { _cfg_wr32((r2 + 0x58u), r1); }
    if (Z) { goto L_001dbb24; }
    r2 = _cfg_rd32((r1 + 0x5cu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_001dbb1c; }
L_001dbb0c:;
    r1 = r2;
    r2 = _cfg_rd32((r2 + 0x5cu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001dbb0c; }
L_001dbb1c:;
    r2 = _cfg_rd32((r0 + 0x5cu));
    _cfg_wr32((r1 + 0x5cu), r2);
L_001dbb24:;
    _cfg_wr32((r0 + 0x54u), r3);
    _cfg_wr32((r0 + 0x5cu), r3);
L_001dbb2c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00138f5c, 184)
extern "C" u32 __h18_lift_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138f5c");
extern "C" u32 __h18_lift_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00138f94; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_00138f90; }
L_00138f80:;
    r1 = _cfg_rd32(r4);
    _cfg_wr32(r4, r0); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00138f80; }
L_00138f90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00138f94:;
    r5 = (r4) + (0x4u);
    r0 = r5;
    r0 = __h18_call_001464f8(r0, r1, r2, r3);
    r0 = (~(0x1u));
L_00138fa4:;
    r1 = _cfg_rd32(r4);
    _cfg_wr32(r4, r0); r1 = 0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00138fa4; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
L_00138fc8:;
    r1 = _cfg_rd32(r0);
    r2 = (0x0u) - (r1);
    _cfg_wr32(r0, r2); r1 = 0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00138fc8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00139008; }
    r1 = r0;
    r0 = 0x471b58u;
    r2 = 0x0u;
    r4 = r2;
    r12 = r2;
    r0 = _cfg_rd32(r0);
    r3 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002a8898(r0, r1, r2, r3);
L_00139008:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140110, 188)
extern "C" u32 ui_func_00140110(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x421738u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0xf4u);
    r0 = ui_func_0014c87c(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x5cu);
    r0 = ui_func_0014c7a0(r0, r1, r2, r3);
    r0 = (r0) - (0x1000u);
    r0 = (r0) - (0xd50u);
    r1 = 0x2980u;
    r3 = 0x4u;
    _cfg_wr32((r1 + r0), r4);
    r0 = (r0) + (0x2800u);
    r1 = 0x14e560u;
    r2 = 0x10u;
    r0 = (r0) + (0x184u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r2 = 0x2bcau;
    r0 = (r0) - (0x2800u);
    r0 = (r0) - (0x184u);
    r1 = 0x0u;
    r3 = (r2) + (0x2u);
    r12 = (r2) + (0x6u);
    _cfg_wr8((r2 + r0), r1);
    _cfg_wr32((r3 + r0), r1);
    _cfg_wr32((r12 + r0), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a94fc, 188)
extern "C" u32 __h18_lift_001a94fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a94fc");
extern "C" u32 __h18_lift_001a94fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0]; s[17] = s[1];
    s[21] = s[2];
    s[18] = s[3];
    s[19] = s[4];
    s[20] = s[5];
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_001db4b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    r1 = (r0) + (0xb4u);
    _cfg_wr32((r0 + 0xbcu), s[21]);
    _cfg_wr32((r0 + 0xc0u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0xc8u));
    r0 = (r0 + 0xc8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r1; }
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001a9584; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr32(r0, r1); }
    if (Z) { goto L_001a9588; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_001a9584; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x3u; }
    if (!Z) { goto L_001a9588; }
L_001a9584:;
    _cfg_wr32(r0, r1);
L_001a9588:;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    _cfg_wr32(_b + 8u, s[20]);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x0010fa74, 192)
extern "C" u32 __h18_lift_0010fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fa74");
extern "C" u32 __h18_lift_0010fa74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x0u;
    r1 = 0x420768u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32(r1);
    r2 = sp;
    r3 = r0;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r3 - 0x30u));
    r0 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((sp + r3), r0);
    r0 = _cfg_rd32((r1 + 0x24u));
    r1 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = r2;
    r0 = __h18_call_001397b0(r0, r1, r2, r3);
    r4 = r0;
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_001393e0(r0, r1, r2, r3);
    r1 = (sp) + (0x1cu);
    r0 = sp;
    r0 = __h18_call_002bba04(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr16(r5, r0);
    if (Z) { goto L_0010fb10; }
    r4 = 0x11464u;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0010fb10:;
    r4 = 0x0u;
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126694, 192)
extern "C" u32 engine_func_00126694(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r5 = r1;
    r9 = 0x40u;
    r6 = 0x4e1f68u;
    r8 = 0x0u;
    r4 = (r6) + (0x1000u);
    if (Z) { goto L_001266f8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (C) { goto L_001266f8; }
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r6) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x60cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001266f8; }
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x1fcu);
    r7 = r0;
    _cfg_wr8((r0 + 0x39u), r9);
    _cfg_wr32((r0 + 0x34u), r8);
    _cfg_wr8((r0 + 0x38u), r8);
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = engine_func_002bd3fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r7);
    goto L_001266fc;
L_001266f8:;
    _cfg_wr32((r4 + 0x208u), r8);
L_001266fc:;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00126748; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (C) { goto L_00126748; }
    r0 = ((r5 << 4u)) - (r5);
    r0 = (r6) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x60cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00126748; }
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x1fcu);
    r5 = r0;
    _cfg_wr8((r0 + 0x39u), r9);
    _cfg_wr32((r0 + 0x34u), r8);
    _cfg_wr8((r0 + 0x38u), r8);
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = engine_func_002bd3fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20cu), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00126748:;
    _cfg_wr32((r4 + 0x20cu), r8);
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

extern "C" u32 __h18_call_0014f5f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f5f0"); // 0x0014f5f0
// DECOMP_FUNC(0x00146c20, 192)
extern "C" u32 __h18_lift_00146c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146c20");
extern "C" u32 __h18_lift_00146c20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_00146c30:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0014f5f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_00146c74; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00146c30; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (C) { goto L_00146c30; }
    r1 = r5;
    r0 = (r4) + (0xcu);
    r0 = __h18_lift_00146c20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
L_00146c74:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r12 = _cfg_rd32(r0);
    r2 = _cfg_rd16((r0 + 0xau));
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = (r2) + (r1);
    if (Z) { goto L_00146cc0; }
    r12 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r3);
    _cfg_wr32(r2, r12);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd16((r0 + 0xau));
    r2 = (r2) + (r3);
    _cfg_wr32((r2 + 0x4u), r1);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r1);
    return r0;
L_00146cc0:;
    _cfg_wr32((r2 + 0x4u), r3);
    _cfg_wr32(r2, r3);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r1);
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00191f7c, 192)
extern "C" u32 battle_func_00191f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44de28u;
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00191fb4; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
L_00191fb4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d1bb8, 192)
extern "C" u32 camp_func_001d1bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r5 + 0x2u));
    if (Z) { goto L_001d1c24; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_001d1c20; }
    r0 = _cfg_rd16(r0);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001d1c20; }
    r0 = _cfg_rd8((r4 + 0x2u));
    r2 = _cfg_rd8((r1 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001d1c20; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001d1c20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001d1c24:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_rd32((r1 + 0x10u));
    r2 = r0;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r3 = s[1];
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_001d1c74; }
    s[0] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r1 = s[1];
    r0 = (r0) - (r1);
L_001d1c74:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103d10, 196)
extern "C" u32 engine_func_00103d10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103d40; }
    r0 = ui_func_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00103d40; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = engine_func_0010d1a8(r0, r1, r2, r3); }
L_00103d40:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = func_0010f464(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019db70, 196)
extern "C" u32 script_vm_func_0019db70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a98u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f9020, 196)
extern "C" u32 script_vm_func_001f9020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447600u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r1);
    r0 = camp_func_0025687c(r0, r1, r2, r3);
    r2 = 0x0u;
L_001f9034:;
    r1 = (r2) + ((r2 << 1u));
    r1 = (r4) + ((r1 << 7u));
    r3 = _cfg_rd8((r1 + 0x34u));
    r1 = (r1 + 0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r1 + 0x174u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001f906c; }
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    if (N == V) { goto L_001f906c; }
    r3 = _cfg_rd8((r1 + 0x7du));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r1 + 0x84u)); }
    if (Z) { (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001f907c; }
L_001f906c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001f9034; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001f907c:;
    r2 = _cfg_rd16s((r0 + 0x14u));
    lr = (r1) + (0x20u);
    r3 = 0x18u;
    s[0] = r2;
    r12 = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x8u), s[0]);
    r2 = _cfg_rd16s((r0 + 0x16u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0xcu), s[0]);
    r2 = _cfg_rd16s((r0 + 0x18u));
    s[0] = r2;
    r2 = (r1) + (0x8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x10u), s[0]);
    r0 = _cfg_rd16s((r0 + 0x1au));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x2cu), s[0]);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (0x84u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r4);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
// DECOMP_FUNC(0x001181f4, 204)
extern "C" u32 __h18_lift_001181f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001181f4");
extern "C" u32 __h18_lift_001181f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4e3f4cu;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00118228; }
    r1 = _cfg_rd32(r4);
    r0 = (r0) + ((r0 << 1u));
    r2 = 0x8u;
    r0 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + r0));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001182b4; }
L_00118228:;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001182b4; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r6 = (~(0x0u));
    r5 = 0x0u;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0011828c; }
    r1 = _cfg_rd32(r4);
    r0 = (r0) + ((r0 << 1u));
    r2 = _cfg_rd32((r1 + (r0 << 2u)));
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x10u), r5);
    _cfg_wr32((r4 + 0xcu), r6);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0011828c:;
    r0 = 0x4e3f4cu;
    _cfg_wr32((r4 + 0x8u), r6);
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001182b4; }
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
L_001182b4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00138734, 204)
extern "C" u32 __h18_lift_00138734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00138734");
extern "C" u32 __h18_lift_00138734(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x74u);
    r7 = (sp) + (0x88u);
    r12 = 0x409780u;
    { u32 _b = r7;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    }
    r0 = (r1) | ((r0 << 16u));
    r7 = (r12) + (0x78u);
    lr = (r12) + (0xc8u);
    { u32 _b = r7;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r7 = (r12) + (0x98u);
    r3 = (((r3 >> 3u)) >= 32u ? 0u : ((r3) >> (((r3 >> 3u)) & 31u)));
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
    { u32 _b = r7;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r7 = (sp) + (0x20u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r7 = (((r4 << 12u)) >= 32u ? 0u : ((r7) << (((r4 << 12u)) & 31u)));
    r4 = (r7) | ((r4 << 8u));
    r7 = (sp) + (0x50u);
    s[2] = _cfg_rd32((r12 + 0xb0u));
    s[0] = _cfg_rd32((r12 + 0xb4u));
    s[1] = _cfg_rd32((r12 + 0xc0u));
    r1 = (r4) | ((r5 << 2u));
    { u32 _b = lr;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x38u), s[2]);
    _cfg_wr32((sp + 0x3cu), s[0]);
    _cfg_wr32((sp + 0x48u), s[1]);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    r7 = (sp) + (0x58u);
    s[4] = _cfg_rd32((r12 + 0xe4u));
    r12 = (r12) + (0xd0u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((sp + 0x6cu), s[4]);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((sp + 0x40u), r0);
    r0 = (r1) | ((r6 << 1u));
    r1 = _cfg_rd32((sp + (r2 << 2u)));
    _cfg_wr32((sp + 0x68u), r2);
    r2 = 0x1u;
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0x44u), r0);
    r1 = 0x38u;
    r0 = (sp) + (0x38u);
    _cfg_wr32((sp + 0x4cu), r3);
    r0 = __h18_call_002ade34(r0, r1, r2, r3);
    sp = (sp) + (0x74u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00132b10, 208)
extern "C" u32 __h18_lift_00132b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132b10");
extern "C" u32 __h18_lift_00132b10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    sp = (sp) - (0x10u);
    r4 = r2;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r2 = _cfg_rd32(r6);
    r1 = r0;
    r0 = r6;
    r2 = _cfg_rd32((r2 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0xcu), N, Z);
    r1 = r0;
    if (Z) { goto L_00132b50; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132bd4; }
L_00132b50:;
    _cfg_logic_f((r4) & (0x8u), N, Z);
    if (Z) { goto L_00132bc8; }
    r0 = sp;
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00132bd4; }
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00132bc8; }
L_00132b88:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { goto L_00132bd4; }
    r0 = (r5) + ((r4 << 3u));
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00132bd4; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r6;
    r0 = __h18_call_002aac10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132bcc; }
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00132b88; }
L_00132bc8:;
    r0 = 0x1u;
L_00132bcc:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00132bd4:;
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001526c0, 208)
extern "C" u32 __h18_lift_001526c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001526c0");
extern "C" u32 __h18_lift_001526c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_sub_f(r0, 0xau, N, Z, C, V);
    lr = (r0 >> 2u);
    { u32 _sa = (r1), _sb = (0x0u), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r3 = static_cast<u32>(_sw); N = (r3 >> 31) != 0; Z = (r3 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r3)) >> 31) != 0); }
    lr = (lr) | ((r1 << 30u));
    r0 = _cfg_sub_f(r0, lr, N, Z, C, V);
    r1 = (r1) - ((r1 >> 2u)) - (C ? 0u : 1u);
    lr = (r0 >> 4u);
    lr = (lr) | ((r1 << 28u));
    r0 = _cfg_add_f(r0, lr, N, Z, C, V);
    r1 = (r1) + ((r1 >> 4u)) + (C ? 1u : 0u);
    lr = (r0 >> 8u);
    lr = (lr) | ((r1 << 24u));
    r0 = _cfg_add_f(r0, lr, N, Z, C, V);
    r1 = (r1) + ((r1 >> 8u)) + (C ? 1u : 0u);
    lr = (r0 >> 16u);
    lr = (lr) | ((r1 << 16u));
    r0 = _cfg_add_f(r0, lr, N, Z, C, V);
    r1 = (r1) + ((r1 >> 16u)) + (C ? 1u : 0u);
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    r0 = (r0 >> 3u);
    r0 = (r0) | ((r1 << 29u));
    r1 = (r1 >> 3u);
    r5 = _cfg_add_f(r0, (r0 << 2u), N, Z, C, V);
    r4 = (r1 << 2u);
    r4 = (r4) | ((r0 >> 30u));
    r4 = (r4) + (r1) + (C ? 1u : 0u);
    r5 = _cfg_add_f(r5, r5, N, Z, C, V);
    r4 = (r4) + (r4) + (C ? 1u : 0u);
    r2 = _cfg_sub_f(r2, r5, N, Z, C, V);
    { u32 _sa = (r3), _sb = (r4), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r3 = static_cast<u32>(_sw); N = (r3 >> 31) != 0; Z = (r3 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r3)) >> 31) != 0); }
    r3 = 0x0u;
    if (N) { r2 = (r2) + (0xau); }
    if (N) { r4 = _cfg_rd32(sp + 0u); r5 = _cfg_rd32(sp + 4u); sp += 12u; return r0; }
    r0 = _cfg_add_f(r0, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    r12 = (r0 << 1u); _cfg_logic_f(r12, N, Z);
    if (Z) { _cfg_logic_f((r1) ^ (0x0u), N, Z); }
    r0 = (r12 >> 20u);
    r3 = (r12 << 10u);
    r2 = (r1 << 11u);
    if (!Z) { r0 = (r0) + (0x7800u); }
    r1 = (r3) | ((r1 >> 21u));
    r0 = (C ? 0x80000000u : 0u) | ((r0) >> 1u);
    if (!Z) { r1 = (r1) | (0x80000000u); }
    r12 = _cfg_asr32(r12, 21u); _cfg_logic_f(r12, N, Z);
    if (Z) { return __h18_call_001559a0(r0, r1, r2, r3); }
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x40000000u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b1870, 212)
extern "C" u32 __h18_lift_001b1870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001b1870");
extern "C" u32 __h18_lift_001b1870(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00282c44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00282c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b18c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_001b18fc; }
    goto L_001b18cc;
L_001b18c0:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_001b18fc; }
L_001b18cc:;
    r0 = _cfg_rd16((r8 + 0x26u));
    r1 = _cfg_rd16((r7 + 0x26u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001b18fc; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x24u));
    r0 = _cfg_rd16((r0 + 0x24u));
    r0 = (r2) - (r0);
L_001b18fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r0 = (r0) + (0x100u);
    r1 = (r1) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r1 = _cfg_rd16s((r1 + 0xb4u));
    r0 = (r0) - (r1);
    return r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00155ef4, 220)
extern "C" u32 __h18_lift_00155ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155ef4");
extern "C" u32 __h18_lift_00155ef4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32(r4);
    r7 = 0x1u;
    _cfg_logic_f((r1) & (((r0 >= 32u) ? 0u : (r7 << (r0 & 31u)))), N, Z);
    if (Z) { goto L_00155fa8; }
    r0 = _cfg_rd8((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00155f2c; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
L_00155f2c:;
    r0 = (r4) + (0x10u);
    r5 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    { u32 _a = (r6 + 0x24u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) | (r1); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00155f98; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155f58; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + 0x24u), r0);
    if (Z) { _cfg_wr32((r4 + 0x4u), r1); }
L_00155f58:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155f70; }
    r1 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x28u), r1);
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
L_00155f70:;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(((r1 >= 32u) ? 0u : (r7 << (r1 & 31u))));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd16((r4 + 0xcu));
    r0 = (r0) - (0x1u);
    _cfg_wr16((r4 + 0xcu), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00155f98:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_00155f70;
L_00155fa8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r2 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155fc8; }
    r0 = (r0) + ((r1 << 2u));
    _cfg_wr32((r0 + 0xcu), s[0]);
    r0 = 0x4ead10u;
    return __h18_call_00159ec0(r0, r1, r2, r3);
L_00155fc8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00141388, 224)
extern "C" u32 __h18_lift_00141388(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00141388");
extern "C" u32 __h18_lift_00141388(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r1 = _cfg_rd32((r3 + 0x294u));
    sp = (sp) - (0x10u);
    r6 = r2;
    _cfg_wr32((r5 + 0x294u), r1);
    r1 = _cfg_rd32((r3 + 0x294u));
    r4 = r3;
    _cfg_wr32((r2 + 0x294u), r1);
    r1 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xb8u));
    r1 = (r1) & (0xffu);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_001413f8; }
    r12 = (r3) + (0x1a8u);
    lr = (sp) + (0x8u);
    r1 = (r4) + (0x148u);
    r3 = 0x0u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = (r6) + (0x148u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32((r0 + 0x70u));
    r3 = (r6) + (0x1a8u);
    r2 = (r5) + (0x148u);
    r1 = (r5) + (0x1a8u);
    r0 = __h18_call_00147300(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001413f8:;
    r1 = (r4) + (0x1a8u);
    r0 = (r5) + (0x1a8u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r1 = (r4) + (0x148u);
    r0 = (r5) + (0x148u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r1 = (r4) + (0x1a8u);
    r0 = (r6) + (0x1a8u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r1 = (r4) + (0x148u);
    r0 = (r6) + (0x148u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x260u));
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x8u), r0);
    r1 = _cfg_rd32((r5 + 0x260u));
    _cfg_wr8((r1 + 0x8u), r0);
    r1 = _cfg_rd32((r6 + 0x260u));
    _cfg_wr8((r1 + 0x8u), r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    s[0] = 0x3f800000u;
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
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

// DECOMP_FUNC(0x00150b50, 224)
extern "C" u32 engine_func_00150b50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x18u);
    r0 = (sp) + (0x38u);
    r5 = r2;
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = (~(0x0u));
    r3 = (sp) + (0x10u);
    r2 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (sp) + (0xcu);
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x0u;
    r0 = func_00152224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150bc0; }
    r0 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150bcc; }
    r3 = r0;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r0 = engine_func_001555e4(r0, r1, r2, r3);
L_00150bc0:;
    sp = (sp) + (0x18u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00150bcc:;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x10u)); }
    if (!Z) { (void)_cfg_add_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00150bc0; }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((r4 + 0x108u));
    r12 = _cfg_rd32((r2 + 0x10u));
    r3 = (r0) + (r1);
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr8((r0 + 0x8u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b9fc, 228)
extern "C" u64 ui_func_002c615c(u32 numerator_bits, u32 denominator_bits);

static __attribute__((always_inline)) inline s32 input_bits_as_s32_0013b9fc(u32 bits) {
    return static_cast<s32>(bits);
}

static __attribute__((always_inline)) inline s32 input_divide_0013b9fc(
    u32 numerator_bits, s32 denominator) {
    const u64 quotient_remainder = ui_func_002c615c(
        numerator_bits, static_cast<u32>(denominator));
    return input_bits_as_s32_0013b9fc(static_cast<u32>(quotient_remainder));
}

extern "C" __attribute__((minsize)) s32 ui_func_0013b9fc(
    s16* output_x, s16* output_y, s32 sample_x, s32 sample_y,
    s32 calibration_a, s32 calibration_b) {
    const u32 sample_x_bits = static_cast<u32>(sample_x);
    const u32 sample_y_bits = static_cast<u32>(sample_y);
    const u32 radius_squared_bits = sample_x_bits * sample_x_bits
                                  + sample_y_bits * sample_y_bits;
    const u32 inner_squared_bits = static_cast<u32>(calibration_a)
                                 * static_cast<u32>(calibration_a);
    const s32 radius_squared = input_bits_as_s32_0013b9fc(radius_squared_bits);
    const s32 inner_squared = input_bits_as_s32_0013b9fc(inner_squared_bits);

    if (radius_squared <= inner_squared) {
        *output_y = 0;
        *output_x = 0;
        return 0;
    }

    const u32 scaled_radius_bits = radius_squared_bits << 14;
    const s32 scaled_radius = input_bits_as_s32_0013b9fc(scaled_radius_bits);
    s32 magnitude = 0;
    if (scaled_radius > 0) {
        s32 power = 1;
        s32 shifted = scaled_radius;
        if (scaled_radius > 1) {
            do {
                power = input_bits_as_s32_0013b9fc(static_cast<u32>(power) << 1);
                shifted >>= 1;
            } while (shifted > power);
        }

        magnitude = power;
        for (;;) {
            const s32 quotient = input_divide_0013b9fc(scaled_radius_bits, magnitude);
            const u32 sum_bits = static_cast<u32>(quotient) + static_cast<u32>(magnitude);
            const s32 next = input_bits_as_s32_0013b9fc(sum_bits) >> 1;
            if (next >= magnitude) break;
            magnitude = next;
        }
    }

    const u32 outer_squared_bits = static_cast<u32>(calibration_b)
                                 * static_cast<u32>(calibration_b);
    s32 delta;
    s32 scale;
    if (input_bits_as_s32_0013b9fc(outer_squared_bits) <= radius_squared) {
        const u32 delta_bits = static_cast<u32>(calibration_b)
                             - static_cast<u32>(calibration_a);
        delta = input_bits_as_s32_0013b9fc(delta_bits);
        scale = input_bits_as_s32_0013b9fc(delta_bits << 7);
    } else {
        const u32 scale_bits = static_cast<u32>(magnitude)
                             - (static_cast<u32>(calibration_a) << 7);
        scale = input_bits_as_s32_0013b9fc(scale_bits);
        const s32 radial = magnitude >> 7;
        delta = input_bits_as_s32_0013b9fc(
            static_cast<u32>(radial) - static_cast<u32>(calibration_a));
    }

    const u32 x_numerator = sample_x_bits * static_cast<u32>(scale);
    const s32 scaled_x = input_divide_0013b9fc(x_numerator, magnitude);
    *reinterpret_cast<u16*>(output_x) = static_cast<u16>(scaled_x);

    const u32 y_numerator = sample_y_bits * static_cast<u32>(scale);
    const s32 scaled_y = input_divide_0013b9fc(y_numerator, magnitude);
    *reinterpret_cast<u16*>(output_y) = static_cast<u16>(scaled_y);
    return static_cast<s16>(static_cast<u16>(delta));
}

// DECOMP_FUNC(0x0011cde8, 236)
extern "C" u32 __h18_lift_0011cde8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011cde8");
extern "C" u32 __h18_lift_0011cde8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x20000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471ba4u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0011ce1c; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0011ce1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012105c, 244)
extern "C" u32 __h18_lift_0012105c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_0012105c");
extern "C" u32 __h18_lift_0012105c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r4 = r0;
    r8 = r1;
    r9 = r2;
    r5 = _cfg_rd32((sp + 0x68u));
    r6 = _cfg_rd32((sp + 0x64u));
    r10 = _cfg_rd32((sp + 0x60u));
    r11 = r3;
    r0 = __h18_call_0012f4c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121104; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001210b8; }
    r0 = __h18_call_002c3b98(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c3b88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    r1 = (r0) + (r7);
    if (C && !Z) { goto L_00121100; }
    r0 = (r6) + (r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { goto L_00121100; }
L_001210b8:;
    r3 = r10;
    r2 = r11;
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0012f954(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00121104; }
    r0 = r8;
    r7 = 0x0u;
    r1 = (sp) + (0x1cu);
    r0 = __h18_call_001419bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((sp + 0x2cu)); }
    r0 = (r7) + ((r7 << 2u));
    r0 = (r0 << 13u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C || Z) { goto L_0012110c; }
L_00121100:;
    r0 = 0x0u;
L_00121104:;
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
L_0012110c:;
    r7 = 0x0u;
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_001419bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((sp + 0x10u)); }
    r2 = r5;
    r1 = r6;
    r3 = r7;
    r0 = (r4) + (0x88u);
    r0 = __h18_call_001310e4(r0, r1, r2, r3);
    r0 = (r4) + (0xa4u);
    _cfg_wr32((r4 + 0xa0u), r0);
    r4 = (r4 + 0xa0u);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r9);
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

// DECOMP_FUNC(0x00131454, 244)
extern "C" u32 __h18_lift_00131454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00131454");
extern "C" u32 __h18_lift_00131454(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00131540; }
L_00131470:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00131530; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_00131530; }
L_001314b0:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_00131524; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00131524; }
L_001314f0:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r2) + ((r0 << 3u));
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd16s((r2 + 0x20u));
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_00131518; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r0 = (r4) + ((r0 << 2u));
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
L_00131518:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_001314f0; }
L_00131524:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_001314b0; }
L_00131530:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00131470; }
L_00131540:;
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
}

// DECOMP_FUNC(0x0015c5c8, 244)
extern "C" u32 __h18_lift_0015c5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c5c8");
extern "C" u32 __h18_lift_0015c5c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r10 = r1;
    r1 = (r4) + (0x1cu);
    r11 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x10u));
    s[16] = _cfg_rd32((sp + 0x30u));
    r1 = (r1) - (r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0015c65c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015c6ac; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = (r0) - (0x58u);
    r1 = _cfg_rd32((r0 - 0x18u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015c6ac; }
    r6 = (r5) + (0xcu);
    r8 = _cfg_rd32((r5 + 0x8u));
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_002b4e44(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015c654; }
    r2 = r9;
    r1 = 0x2u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r6)(r0, r1, r2, r3);
L_0015c654:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015c6ac; }
L_0015c65c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32(sp, s[16]);
    r3 = r11;
    r5 = (r0) - (0x58u);
    r2 = r7;
    r1 = r10;
    r0 = r5;
    r0 = __h18_call_0015d944(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0015c6a0; }
    r0 = (r7) & (0xffu);
    _cfg_wr32((r5 + 0x40u), r0);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_0015dadc(r0, r1, r2, r3);
    r0 = r5;
L_0015c6a0:;
    sp = (sp) + (0x4u);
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
L_0015c6ac:;
    sp = (sp) + (0x4u);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x001a0d7c, 244)
extern "C" u32 __h18_lift_001a0d7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a0d7c");
extern "C" u32 __h18_lift_001a0d7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r6 = 0x43dc58u;
    r0 = 0x2fu;
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x36u;
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x74u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a0dc4; }
L_001a0dac:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x74u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001a0dac; }
L_001a0dc4:;
    r0 = _cfg_rd16s((r4 + 0x7eu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a0dec; }
L_001a0dd4:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x7eu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001a0dd4; }
L_001a0dec:;
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xb4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0e0c; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb4u), r5);
L_001a0e0c:;
    r0 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0e20; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xacu), r5);
L_001a0e20:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0e34; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xb0u), r5);
L_001a0e34:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0e48; }
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r6, r5);
L_001a0e48:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0018ae60, 248)
extern "C" u32 engine_func_0018ae60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r6 = r2;
    r4 = 0x0u;
    r0 = 0x1u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018aee4; }
    r0 = 0x44e098u;
    r2 = 0x4c53c4u;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r2) + (0x0u); }
    if (Z) { goto L_0018aeac; }
    r0 = 0x4c53c4u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r4 = (r2) + (0x20u); }
    if (Z) { goto L_0018aeb0; }
L_0018aeac:;
    r0 = (r2) + (0x20u);
L_0018aeb0:;
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018af00; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r0) & (0x22u), N, Z);
    if (Z) { goto L_0018aee8; }
    _cfg_wr32((r4 + 0x8u), r6);
    r4 = (r4 + 0x8u);
    r0 = (r0) & ~(0x30u);
    _cfg_wr32((r4 + 0x8u), r7);
    r4 = (r4 + 0x8u);
    r0 = (r0) | (0x400u);
    r0 = (r0) | (0x108u);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r0);
L_0018aee4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0018aee8:;
    _cfg_wr32((r4 + 0x4u), r5);
    r4 = (r4 + 0x4u);
    r0 = (r0) | (0x400u);
    _cfg_wr32((r4 + 0x8u), r7);
    r4 = (r4 + 0x8u);
    r0 = (r0) | (0x5u);
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0018af00:;
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (Z) { goto L_0018aee4; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_logic_f((r1) & (0x22u), N, Z);
    if (Z) { goto L_0018af38; }
    _cfg_wr32((r0 + 0x8u), r6);
    r0 = (r0 + 0x8u);
    r1 = (r1) & ~(0x30u);
    _cfg_wr32((r0 + 0x8u), r7);
    r0 = (r0 + 0x8u);
    r1 = (r1) | (0x400u);
    r1 = (r1) | (0x108u);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0018af38:;
    _cfg_wr32((r0 + 0x4u), r5);
    r0 = (r0 + 0x4u);
    r1 = (r1) | (0x400u);
    _cfg_wr32((r0 + 0x8u), r7);
    r0 = (r0 + 0x8u);
    r1 = (r1) | (0x5u);
    _cfg_wr32((r0 + 0x10u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130244, 252)
extern "C" u32 __h18_lift_00130244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00130244");
extern "C" u32 __h18_lift_00130244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[656];
    _cfg_zero_sp(sp_buf, 656u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 656));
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
    sp = (sp) - (0x20cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = r0;
    r7 = 0x106u;
    r8 = 0x0u;
    _cfg_wr8((r0 + 0x1cu), r2);
    if (Z) { goto L_001302c8; }
    r2 = 0x0u;
    r9 = r1;
    r6 = 0x1u;
    r5 = (r4) + (0x4u);
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002acb3du)(r0, r1, r2, r3);
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (C && !Z) { r2 = r7; }
    r1 = r9;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002acb3du)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r8);
    _cfg_wr32((r5 + 0x10u), r8);
    _cfg_wr32((r5 + 0x4u), r8);
    r1 = sp;
    r0 = r5;
    r2 = r6;
    _cfg_wr32((r5 + 0x8u), r8);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_asr32(r0, 31u);
    sp = (sp) + (0x20cu);
    r0 = (r0) + (0x1u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_001302c8:;
    r4 = (r0) + (0x4u);
    r2 = 0x0u;
    r5 = 0x1u;
    r6 = r1;
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002acb3du)(r0, r1, r2, r3);
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (C && !Z) { r2 = r7; }
    r1 = r6;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002acb3du)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r8);
    _cfg_wr32((r4 + 0x10u), r8);
    _cfg_wr32((r4 + 0x4u), r8);
    r1 = sp;
    r0 = r4;
    r2 = r5;
    _cfg_wr32((r4 + 0x8u), r8);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!N) { goto L_00130330; }
    r1 = 0x13032cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_00130330:;
    sp = (sp) + (0x20cu);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x0015258c, 252)
extern "C" u32 func_0015258c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0xff000000u;
    r3 = (r12) & ~((r1 << 1u)); _cfg_logic_f(r3, N, Z);
    if (!Z) { r2 = (r12) & ~((r0 << 1u)); _cfg_logic_f(r2, N, Z); }
    if (Z) { return func_00152688(r0, r1, r2, r3); }
    r12 = 0xff0000u;
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    r3 = (r12) & ((r1 >> 7u));
    if (!Z) { r3 = (r3) | (0x5u); }
    r2 = (r12) & ((r0 >> 7u)); _cfg_logic_f(r2, N, Z);
    if (!Z) { _cfg_logic_f((r3) & (r12), N, Z); }
    if (Z) { return func_00152694(r0, r1, r2, r3); }
    r12 = 0x80000000u;
    r0 = (r12) | ((r0 << 8u));
    r1 = (r12) | ((r1 << 8u));
    r3 = (r3) - (0x10000u);
L_001525c8:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_001525f8; }
    (void)_cfg_sub_f(r0, 0x80000000u, N, Z, C, V);
    r3 = (r3) & ~(0x2u);
    if (!C) { goto L_001525ec; }
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    r3 = (r3) | (0x2u);
    if (N != V) { r0 = (0x0u) - (r0); }
    if (N != V) { r3 = (r3) ^ (0x1u); }
L_001525ec:;
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    r2 = (r2) - (0x10000u);
    goto L_001525c8;
L_001525f8:;
    r12 = _cfg_asr32(r12, (_cfg_asr32(r2, 16u)) >= 32u ? 31u : (_cfg_asr32(r2, 16u)));
    (void)_cfg_sub_f(r12, _cfg_asr32(r3, 16u), N, Z, C, V);
    if (N != V) { goto L_0015261c; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_0015261c; }
    if (Z) { goto L_00152658; }
L_00152610:;
    r0 = (r0) - ((r1 << 1u));
    r0 = (0x0u) - (r0);
    r3 = (r3) ^ (0x1u);
L_0015261c:;
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (C) { goto L_00152670; }
    if (N) { goto L_00152664; }
    if (Z) { goto L_0015264c; }
    r12 = _cfg_clz32(r0);
    r12 = (r12) + (0x1u);
    r0 = ((r12) >= 32u ? 0u : ((r0) << ((r12) & 31u)));
    r2 = (r2) - ((r12 << 16u));
L_0015263c:;
    r12 = _cfg_sub_f(0x0u, r2, N, Z, C, V);
    if (N != V) { goto L_00152678; }
    r0 = 0x0u;
    return r0;
L_0015264c:;
    r0 = (((r3 << 29u)) >= 32u ? 0u : ((r0) << (((r3 << 29u)) & 31u)));
    r0 = (r0) & (0x80000000u);
    return r0;
L_00152658:;
    _cfg_logic_f((r3) & (0x2u), N, Z);
    if (Z) { goto L_0015261c; }
    goto L_00152610;
L_00152664:;
    r2 = _cfg_sub_f(r2, 0x10000u, N, Z, C, V);
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    if (Z || (N != V)) { goto L_0015263c; }
L_00152670:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015263c; }
L_00152678:;
    r2 = (((r2 << 7u)) >= 32u ? 0u : ((r2) << (((r2 << 7u)) & 31u)));
    r0 = (r2) | ((r0 >> 9u));
    r0 = (r0) | ((r3 << 31u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ff88c, 252)
extern "C" u32 __h18_lift_001ff88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ff88c");
extern "C" u32 __h18_lift_001ff88c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    r8 = 0x0u;
    if (!N) { goto L_001ff8fc; }
    r0 = __h18_call_00254a64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_001ff968; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_001ff954; }
L_001ff8e4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
    /* nop/hint */
    goto L_001ff968;
L_001ff8fc:;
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
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!N) { goto L_001ff970; }
    r0 = __h18_call_00254a64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_001ff968; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001ff8e4; }
L_001ff954:;
    /* nop/hint */
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ff8e4;
L_001ff968:;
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
L_001ff970:;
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

// DECOMP_FUNC(0x0013912c, 260)
extern "C" u32 __h18_lift_0013912c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013912c");
extern "C" u32 __h18_lift_0013912c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x38u);
    r6 = r0;
    r0 = 0x0u;
    r2 = 0x420768u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32(r2);
    r4 = r1;
    r1 = (sp) + (0x4u);
    r3 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = _cfg_rd32((r3 - 0x30u));
    r0 = _cfg_rd32((r2 + 0x20u));
    _cfg_wr32((r1 + r3), r0);
    r0 = _cfg_rd32((r2 + 0x24u));
    r1 = (sp) + (0x24u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_001397b0(r0, r1, r2, r3);
    r5 = r0;
    r0 = (sp) + (0x24u);
    r0 = __h18_call_001393e0(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x28u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C || Z) { goto L_001391c8; }
    r1 = (sp) + (0x24u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bba04(r0, r1, r2, r3);
    r4 = 0xc8a11465u;
    r1 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001391c8:;
    r0 = (r0) - (r4);
    _cfg_wr16((sp + 0x28u), r0);
    r1 = (sp) + (0x24u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bba04(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x28u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr16(r6, r0);
    if (Z) { goto L_00139208; }
    r4 = 0x11464u;
    r1 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00139208:;
    r4 = 0x0u;
    r1 = r4;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bb9c8(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001558f8, 272)
extern "C" u32 __h18_lift_001558f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001558f8");
extern "C" u32 __h18_lift_001558f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = lr; u32 _wb = (lr + 0x4u); r4 = _cfg_rd32(_a); lr = _wb; }
    _cfg_logic_f((r4) & (r4), N, Z);
    if (N) { goto L_00155910; }
    r2 = (r1 << 1u);
    (void)_cfg_sub_f(r2, 0xff000000u, N, Z, C, V);
    if (C && !Z) { goto L_00155938; }
L_00155910:;
    r3 = (r0 << 1u);
    (void)_cfg_sub_f(r3, 0xff000000u, N, Z, C, V);
    if (C && !Z) { goto L_00155938; }
    if (!Z) { goto L_00155940; }
    r12 = (r0 >> 31u);
    (void)_cfg_sub_f(r2, 0xff000000u, N, Z, C, V);
    r12 = (r12) + ((r12 << 1u));
    r12 = (r12) + (0x2u);
    if (Z) { r12 = (r12) + ((r1 >> 31u)) + (C ? 1u : 0u); }
    goto L_00155944;
L_00155938:;
    r12 = 0x8u;
    goto L_00155944;
L_00155940:;
    r12 = (r1 >> 31u);
L_00155944:;
    r3 = (r12) + ((r12 << 1u));
    r4 = (((r3) & 0xFFu) >= 32u ? 0u : ((r4) >> ((r3) & 31u)));
    r4 = (r4) & (0x7u);
    r12 = _cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (C) { goto L_00155964; }
    r12 = (lr) + ((r4 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00155964:;
    switch (r12) { case 0u: goto L_00155984; case 1u: goto L_00155988; case 2u: goto L_00155978; default: break; }
    r0 = r0;
    goto L_00155984;
    goto L_00155988;
    goto L_00155978;
L_00155978:;
    r0 = 0x80000000u;
    r0 = (r0) - (0x400000u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00155984:;
    r0 = r1;
L_00155988:;
    r2 = (r0 << 1u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r2 = _cfg_sub_f(0x1000000u, r2, N, Z, C, V); }
    if (C && !Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = 0x0u;
    return r0;
    _cfg_logic_f((r1) & (0x80000000u), N, Z);
    if (Z) { return r0; }
    r1 = (r1) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { return __h18_call_00158fd4(r0, r1, r2, r3); }
    r3 = (r1 >> 16u); _cfg_logic_f(r3, N, Z);
    if (Z) { r1 = (r1 << 16u); }
    if (Z) { r12 = 0x10u; }
    if (!Z) { r12 = 0x0u; }
    r3 = (r1 >> 24u); _cfg_logic_f(r3, N, Z);
    if (Z) { r1 = (r1 << 8u); }
    if (Z) { r12 = (r12) + (0x8u); }
    r3 = (r1 >> 28u); _cfg_logic_f(r3, N, Z);
    if (Z) { r1 = (r1 << 4u); }
    if (Z) { r12 = (r12) + (0x4u); }
    r3 = (r1 >> 30u); _cfg_logic_f(r3, N, Z);
    if (Z) { r1 = (r1 << 2u); }
    if (Z) { r12 = (r12) + (0x2u); }
    r3 = (r1 >> 31u); _cfg_logic_f(r3, N, Z);
    if (Z) { r12 = (r12) + (0x1u); }
    r3 = (0x20u) - (r12);
    if (Z) { r1 = (r1 << 1u); }
    r1 = (r1) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r2 >> (r3 & 31u))));
    r2 = (((r12) & 0xFFu) >= 32u ? 0u : ((r2) << ((r12) & 31u)));
    r0 = (r0) - (r12);
    r0 = (r0) + (0x1u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015701c, 272)
extern "C" u32 __h18_lift_0015701c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015701c");
extern "C" u32 __h18_lift_0015701c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_00157040; case 1u: goto L_00157098; case 2u: goto L_001570bc; case 3u: goto L_00157028; case 4u: goto L_00157108; default: break; } }
L_00157028:;
    return r0;
L_00157040:;
    r3 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = _cfg_rd32((r0 + 0x10u)); }
    r1 = 0x1u;
    if (Z || (N != V)) { goto L_00157028; }
L_00157054:;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r2 = s[0];
    _cfg_wr32((r0 + 0x4u), s[0]);
    (void)_cfg_sub_f(r2, 0xbd000000u, N, Z, C, V);
    if (C) { goto L_00157088; }
    r1 = _cfg_rd16((r0 + 0x14u));
    s[0] = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr8(r0, r2);
L_00157080:;
    _cfg_wr16((r0 + 0x16u), r1);
    return r0;
L_00157088:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (N != V) { goto L_00157054; }
    return r0;
L_00157098:;
    r2 = _cfg_rd16((r0 + 0x16u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r2) - (r1); }
    if (!Z && (N == V)) { goto L_00157080; }
    r12 = 0x0u;
    r3 = 0x2u;
    _cfg_wr16((r0 + 0x16u), r12);
    r1 = (r1) - (r2);
    _cfg_wr8(r0, r3);
L_001570bc:;
    s[1] = r1;
    r2 = _cfg_rd8((r0 + 0x18u));
    r3 = 0x41469cu;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    r2 = (r3) + ((r2 << 1u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = _cfg_rd16s(r2);
    s[1] = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00157028; }
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr8(r0, r1);
    return r0;
L_00157108:;
    s[0] = r1;
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x4u), s[1]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a8158, 276)
extern "C" u32 camp_func_001a8158(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a8184; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001a81e8; }
    goto L_001a81e4;
L_001a8184:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001a81f8; }
    r0 = r2;
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r2 = _cfg_rd8((r6 + 0x5u));
    r0 = _cfg_rd8((r0 + 0x5u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001a81e8; }
    r1 = _cfg_rd32(r5);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a81ec; }
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001a81e8; }
L_001a81e4:;
    r0 = 0x1u;
L_001a81e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001a81ec:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a8200; }
L_001a81f8:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001a8200:;
    r0 = r1;
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r2 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001a81e8; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return func_0029226c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013861c, 280)
extern "C" u32 camp_func_0013861c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x190u, N, Z, C, V);
    sp = (sp) - (0x40u);
    if (!C || Z) { goto L_001386a4; }
    r4 = r0;
    r1 = r0;
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r0 = camp_func_002aa224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00138688; }
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r5 = r0;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r1 = 0x1453fcu;
    r2 = r0;
    r3 = 0x3cu;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x24u), r4);
    r0 = script_vm_func_002b48dc(r0, r1, r2, r3);
L_00138688:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001386c4; }
    r0 = _cfg_rd32((r0 + 0x38u));
    sp = (sp) + (0x40u);
    r0 = (r0) & (0x40000000u);
    r0 = (((r0 >> 30u)) >= 32u ? 0u : ((r0) >> (((r0 >> 30u)) & 31u)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001386a4:;
    /* nop */
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001386c4; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r1 = (r1) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_001386d0; }
L_001386c4:;
    sp = (sp) + (0x40u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001386d0:;
    r3 = (r0) + ((r1 << 1u));
    r2 = _cfg_rd8((r3 + 0x58u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138704; }
    r2 = _cfg_rd8((r3 + 0x5au));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138710; }
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001386d0; }
    sp = (sp) + (0x40u);
    r0 = 0x9u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00138704:;
    sp = (sp) + (0x40u);
    r0 = (r1) + (0x1u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00138710:;
    sp = (sp) + (0x40u);
    r0 = (r1) + (0x2u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ae31c, 280)
extern "C" u32 engine_func_001ae31c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r9 = r2;
    r7 = _cfg_rd32((sp + 0x24u));
    r8 = _cfg_rd32((sp + 0x20u));
    r6 = r3;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ae428; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001ae428; }
    (void)_cfg_sub_f(r4, 0x400u, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001ae428; }
    r1 = 0x20u;
    r0 = engine_func_002c3b48(r0, r1, r2, r3);
    r0 = 0x670u;
    r0 = func_00284a98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r5, r0);
    if (Z) { goto L_001ae424; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x48u), r1);
    r1 = 0x40bac0u;
    (void)_cfg_sub_f(r4, 0x200u, N, Z, C, V);
    _cfg_wr32((r0 + 0x3cu), r1);
    r1 = (r1) + (0x2100u);
    _cfg_wr32((r0 + 0x40u), r1);
    r1 = (r1) + (0x2100u);
    _cfg_wr32((r0 + 0x44u), r1);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = 0x400u;
    _cfg_wr32((r5 + 0x18u), r0);
    if (!C || Z) { r0 = 0x200u; }
    if (!C || Z) { _cfg_wr32((r5 + 0x18u), r0); }
    (void)_cfg_sub_f(r4, 0x100u, N, Z, C, V);
    if (!C || Z) { r0 = 0x100u; }
    if (!C || Z) { _cfg_wr32((r5 + 0x18u), r0); }
    _cfg_wr32((r5 + 0x8u), r6);
    _cfg_wr32((r5 + 0x1cu), r7);
    r0 = (((r6 << 2u)) >= 32u ? 0u : ((r0) << (((r6 << 2u)) & 31u)));
    _cfg_wr32((r5 + 0x14u), r8);
    r0 = func_00284a98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_001ae424; }
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (r9) + ((r9 >> 1u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = (r0) * (r1);
    r4 = 0x0u;
    if (!C || Z) { goto L_001ae418; }
L_001ae3f4:;
    r0 = r7;
    r0 = func_00284a98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    if (Z) { goto L_001ae428; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (C && !Z) { goto L_001ae3f4; }
L_001ae418:;
    r0 = (r6) - (0x1u);
    _cfg_wr32((r5 + 0xcu), r0);
    r0 = 0x1u;
L_001ae424:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_001ae428:;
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

// DECOMP_FUNC(0x00159dc4, 288)
extern "C" u32 __h18_lift_00159dc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00159dc4");
extern "C" u32 __h18_lift_00159dc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r5 = 0x44e7c0u;
    r0 = _cfg_rd8((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00159e30; }
    r2 = 0x952b80u;
    r0 = 0x4e6f64u;
    r3 = 0x0u;
    r0 = __h18_call_0015d44c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r5 + 0x1u), r0); }
    if (Z) { goto L_00159e30; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r4 = r0;
    r0 = 0x4e6f64u;
    r8 = r1;
    r0 = __h18_call_0015d298(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x5u), r7);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r2 = _cfg_sub_f(r0, r4, N, Z, C, V);
    r0 = (r1) - (r8) - (C ? 0u : 1u);
    _cfg_wr32((r6 + 0x4u), r0);
    _cfg_wr32(r6, r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00159e30:;
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00159e50; }
    r0 = 0x44e7c8u;
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
    r0 = 0x44e7c8u;
    /* nop/hint */
    r0 = __h18_call_00138f5c(r0, r1, r2, r3);
L_00159e50:;
    r0 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00159e6c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    r0 = 0x4a95c0u;
    return __h18_call_002bb490(r0, r1, r2, r3);
L_00159e6c:;
    r0 = 0x4e6f64u;
    r0 = __h18_call_0015d4ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r4 = r0;
    r0 = 0x4e6f64u;
    r8 = r1;
    r0 = __h18_call_0015d298(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x5u), r7);
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r0 = _cfg_sub_f(r0, r4, N, Z, C, V);
    r1 = (r1) - (r8) - (C ? 0u : 1u);
    { u32 _a = r6; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b4a54, 288)
extern "C" u32 __h18_lift_001b4a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b4a54");
extern "C" u32 __h18_lift_001b4a54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44cda0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32(r0);
    r5 = _cfg_add_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r5 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001b4aa8; }
    r0 = 0x49f91cu;
    r6 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b4ab0; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_001b4aa8; }
    r0 = (r0) | (0x2u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
L_001b4aa8:;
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
L_001b4ab0:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    r1 = (r0) & (0x2u);
    if (Z) { goto L_001b4ae8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b4b04; }
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    goto L_001b4b04;
L_001b4ae8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b4b04; }
    r0 = (r0) | (0x2u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
L_001b4b04:;
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b4aa8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = (r5) + (0x4u);
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[16] = 0x0u;
    r0 = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    s[2] = s[16];
    s[0] = s[16];
    r1 = 0x0u;
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r0 = __h18_call_00287300(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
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

// DECOMP_FUNC(0x001ee1d0, 288)
extern "C" u32 __h18_lift_001ee1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee1d0");
extern "C" u32 __h18_lift_001ee1d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x200u);
    r5 = r0;
    r0 = _cfg_rd8s((r6 + 0xe6u));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { r0 = 0x4u; }
    if (N == V) { _cfg_wr8((r5 + 0x2e6u), r0); }
    r0 = _cfg_rd8s((r6 + 0xe6u));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N != V) { r2 = (r0) + ((r0 << 4u)); }
    if (N != V) { r2 = (r1) + ((r2 << 2u)); }
    if (N == V) { goto L_001ee2d8; }
L_001ee208:;
    r12 = (r0) + (r4);
    r3 = _cfg_rd32((r2 + 0x1cu));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x1cu));
    r3 = (r12) - (r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x328u), r3);
    if (Z || (N != V)) { goto L_001ee2dc; }
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001ee27c; }
    r2 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0xe6u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd16((r0 + 0x3cu));
    r1 = s[0];
    r1 = (r2) - (r1);
    _cfg_wr16((r0 + 0x3cu), r1);
L_001ee27c:;
    r0 = _cfg_rd8s((r6 + 0xe6u));
    r1 = (r0) + (r4);
    r2 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r1 << 4u));
    r2 = (r5) + ((r2 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r12 = _cfg_rd32((r2 + 0x1cu));
    r3 = _cfg_rd16s((r2 + 0x3cu));
    r4 = _cfg_rd32((r0 + 0x1cu));
    r2 = _cfg_rd16s((r0 + 0x3cu));
    r12 = (r4) - (r12);
    r2 = (r2) - (r3);
    s[1] = r12;
    s[0] = r2;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x22cu), s[2]);
    r0 = _cfg_rd16s((r0 + 0x3cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x258u), s[0]);
    _cfg_wr8((r5 + 0x2e6u), r1);
L_001ee2d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001ee2dc:;
    r4 = (r4) + (0x1u);
    r3 = (r0) + (r4);
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001ee208; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014c9bc, 296)
extern "C" u32 __h18_lift_0014c9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0014c9bc");
extern "C" u32 __h18_lift_0014c9bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r4 = r1;
    r10 = 0x0u;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r0 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014cad8; }
L_0014c9dc:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = (r10) + ((r10 << 2u));
    r0 = _cfg_rd32((r0 + 0x318u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0014cac4; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_0014cac4; }
L_0014ca20:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_0014cab8; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0x0u;
    r11 = _cfg_rd32((r0 + (r6 << 4u)));
    r0 = r11;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0014cab8; }
L_0014ca64:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r2) + ((r0 << 3u));
    r2 = (r5) + ((r2 << 2u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0014caac; }
    r1 = _cfg_rd8((r4 + 0x2au));
    r0 = r11;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) + (0x4u);
    sp = (sp) + (0x14u);
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) - (0x14u);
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
L_0014caac:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014ca64; }
L_0014cab8:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_0014ca20; }
L_0014cac4:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = (r10) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x310u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014c9dc; }
L_0014cad8:;
    sp = (sp) + (0x14u);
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
}

// DECOMP_FUNC(0x001ab900, 296)
extern "C" u32 __h18_lift_001ab900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ab900");
extern "C" u32 __h18_lift_001ab900(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd8((r1 + 0x83u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ab934; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd8((r1 + 0x83u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ab934; }
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd8((r0 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ab938; }
L_001ab934:;
    r0 = 0x1u;
L_001ab938:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015db38, 300)
extern "C" u32 engine_func_0015db38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r0;
    r0 = _cfg_rd32((r1 + 0x310u));
    sp = (sp) - (0x1cu);
    r4 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x318u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015dc20; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = r2;
    r0 = engine_func_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r1 = r0;
    if (!Z && (N == V)) { r1 = 0x8u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_0015db9c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0015dc20; }
L_0015db9c:;
    r2 = (sp) + (0x8u);
L_0015dba0:;
    r3 = _cfg_rd8s((r4 + r0));
    (void)_cfg_sub_f(r3, 0x3au, N, Z, C, V);
    _cfg_wr8((r2 + r0), r3);
    if (Z) { goto L_0015dbc0; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015dba0; }
    goto L_0015dc20;
L_0015dbc0:;
    r0 = _cfg_rd8((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x61u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((sp + 0x9u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x6fu, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((sp + 0xau)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V); }
    if (!Z) { goto L_0015dc20; }
    r0 = _cfg_rd32((r6 + 0x310u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015dc20; }
L_0015dbec:;
    r0 = _cfg_rd32((r6 + 0x318u));
    r1 = (r4) + ((r4 << 2u));
    r5 = (r0) + ((r1 << 4u));
    r1 = (r5) + (0x24u);
    r0 = (sp) + (0x8u);
    r0 = engine_func_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0015dc34; }
    r0 = _cfg_rd32((r6 + 0x310u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015dbec; }
L_0015dc20:;
    r1 = 0x0u;
    r0 = r7;
    r0 = engine_func_002a13d0(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0015dc34:;
    r0 = (r5) + (0x8u);
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((sp + 0x4u), r0);
    r2 = (r5) + (0x24u);
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd32((r5 + 0x20u));
    r1 = r6;
    r0 = r7;
    r0 = engine_func_0015e600(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c5ec, 304)
extern "C" s32 input_mode_is_four_00128c2c() __asm__("func_00128c2c");
extern "C" void clamp_input_calibration_001285c4(s16* calibration) __asm__("func_001285c4");
extern "C" s32 read_input_ring_0012a758(u8* source, u8* output, s32 requested,
                                           s32* count, u64* timestamp, u32* index)
    __asm__("func_0012a758");
extern "C" u32 normalize_input_sample_00128610(s16* calibration, s16* output_x,
                                                 s16* output_y, s32 sample_x,
                                                 s32 sample_y)
    __asm__("func_00128610");
extern "C" s32 input_global_flag_a_002bb978() __asm__("func_002bb978");
extern "C" s32 input_global_flag_b_002bc9c8() __asm__("func_002bc9c8");
extern "C" void postprocess_input_words_0013bcac(u8* output) __asm__("func_0013bcac");

extern "C" s32 func_0011c5ec(u8* context, u8* output) {
    // The original prepares these out-parameters even when the ring read fails.
    u64 timestamp = 0xFFFFFFFFFFFFFFFFull;
    u32 index = 0xFFFFFFFFu;
    s32 count;

    if (input_mode_is_four_00128c2c() != 0) return 0;

    auto* calibration = reinterpret_cast<s16*>(context + 0x0C);
    clamp_input_calibration_001285c4(calibration);

    // Keep the original two loads separate: context[0] is a pointer to a
    // source object whose second word is the ring buffer handle.
    const u32 source_object = *reinterpret_cast<const u32*>(context);
    auto* source = reinterpret_cast<u8*>(
        *reinterpret_cast<const u32*>(source_object + 4));
    read_input_ring_0012a758(source, output, 1, &count, &timestamp, &index);
    if (count <= 0) return 0;

    auto* output_x = reinterpret_cast<s16*>(output + 0x0C);
    auto* output_y = reinterpret_cast<s16*>(output + 0x0E);
    const s32 sample_x = *output_x;
    const s32 sample_y = *output_y;
    normalize_input_sample_00128610(calibration, output_x, output_y,
                                    sample_x, sample_y);

    if (context[0x30] != 0) {
        *reinterpret_cast<u32*>(context + 8) = *reinterpret_cast<u32*>(output);
        // The original publishes the prior word before clearing this marker.
        asm volatile("" ::: "memory");
        context[0x30] = 0;
    }

    const u32 new_state = *reinterpret_cast<u32*>(output) & ~0x2000u;
    *reinterpret_cast<u32*>(output) = new_state;
    const u32 old_state = *reinterpret_cast<u32*>(context + 8);
    *reinterpret_cast<u32*>(output + 4) = (new_state ^ old_state) & ~old_state;
    // Preserve the original output-store order before the reverse-transition word.
    asm volatile("" ::: "memory");
    *reinterpret_cast<u32*>(output + 8) = old_state & ~new_state;

    if (input_global_flag_a_002bb978() != 0 &&
        input_global_flag_b_002bc9c8() == 0) {
        *reinterpret_cast<u32*>(output) = 0;
        asm volatile("" ::: "memory");
        *reinterpret_cast<u32*>(output + 8) = 0;
        asm volatile("" ::: "memory");
        *reinterpret_cast<u32*>(output + 4) = 0;
        asm volatile("" ::: "memory");
        *reinterpret_cast<u16*>(output + 0x0C) = 0;
        asm volatile("" ::: "memory");
        *reinterpret_cast<u16*>(output + 0x0E) = 0;
    }

    // This context snapshot intentionally precedes the optional postprocess.
    *reinterpret_cast<u32*>(context + 8) = *reinterpret_cast<u32*>(output);
    if (*reinterpret_cast<const u8*>(0x00471AD8) == 0)
        postprocess_input_words_0013bcac(output);
    return 1;
}

// DECOMP_FUNC(0x00158164, 304)
extern "C" u32 __h18_lift_00158164(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00158164");
extern "C" u32 __h18_lift_00158164(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r0 = (sp) + (0x24u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x8u;
    if (C && !Z) { r2 = r0; }
    r6 = _cfg_rd32((sp + 0x20u));
    r7 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r4 + 0xd0u), r2);
    _cfg_wr8((r4 + 0xc4u), r6);
    _cfg_wr8((r4 + 0xc5u), r5);
    _cfg_wr32((r4 + 0xccu), r7);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xc8u), r12);
    if (Z) { goto L_001581d8; }
L_001581ac:;
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { goto L_001581cc; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (C) { goto L_001581d8; }
    r2 = (r4) + ((r0 << 5u));
    r2 = (r2) + (0x1800u);
    r2 = (r2) + (0x2d8u);
    _cfg_wr8(r2, r8);
L_001581cc:;
    r3 = (r3 >> 1u); _cfg_logic_f(r3, N, Z);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_001581ac; }
L_001581d8:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r2 = 0x4u;
    if (C && !Z) { r0 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0xd4u), r0);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00158244; }
    _cfg_wr32((r4 + 0x64u), r1);
    r0 = _cfg_rd32((r4 + 0xd0u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0015823c; }
L_00158208:;
    r0 = _cfg_rd32((r4 + 0x64u));
    r0 = __h18_call_0015c514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00158248; }
    r1 = (r6) + ((r6 << 2u));
    r2 = (r1) + ((r6 << 3u));
    r6 = (r6) + (0x1u);
    r1 = (r4) + ((r2 << 6u));
    _cfg_wr32((r1 + 0xd8u), r0);
    r0 = _cfg_rd32((r4 + 0xd0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_00158208; }
L_0015823c:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x50u), r8);
L_00158244:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00158248:;
    r9 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = r9;
    if (!C || Z) { goto L_00158280; }
L_00158258:;
    r0 = (r5) + ((r5 << 2u));
    r1 = (r0) + ((r5 << 3u));
    r0 = _cfg_rd32((r4 + 0x64u));
    r7 = (r4) + ((r1 << 6u));
    r1 = _cfg_rd32((r7 + 0xd8u));
    r0 = __h18_call_002a2268(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    _cfg_wr32((r7 + 0xd8u), r9);
    if (C && !Z) { goto L_00158258; }
L_00158280:;
    r0 = r4;
    r0 = __h18_call_002c423c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x10u), r8);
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

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
// DECOMP_FUNC(0x00111968, 312)
extern "C" u32 __h18_lift_00111968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00111968");
extern "C" u32 __h18_lift_00111968(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r2;
    r1 = 0x0u;
    r0 = 0x18u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = r0;
    if (Z) { r0 = 0x44e070u; }
    if (!Z) { r0 = 0x44e068u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = _cfg_rd8((r0 + r7));
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00111a0c; }
    r0 = (r1) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z || (N != V)) { goto L_00111a0c; }
L_001119c8:;
    r12 = (r2) + ((r2 << 2u));
    r12 = (r12) + ((r2 << 5u));
    r7 = _cfg_rd8((r4 + (r12 << 2u)));
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z) { goto L_00111a00; }
    r12 = (r4) + ((r12 << 2u));
    r7 = _cfg_rd8((r12 + 0x1u));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (Z) { r12 = _cfg_rd16((r12 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r12, r3, N, Z, C, V); }
    if (!Z) { goto L_00111a00; }
    r0 = (r2) + ((r2 << 2u));
    r0 = (r0) + ((r2 << 5u));
    goto L_00111a48;
L_00111a00:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { goto L_001119c8; }
L_00111a0c:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_00111a90; }
L_00111a14:;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r2) + ((r0 << 5u));
    r12 = _cfg_rd8((r4 + (r2 << 2u)));
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (!Z) { goto L_00111a50; }
    r12 = (r4) + ((r2 << 2u));
    r7 = _cfg_rd8((r12 + 0x1u));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (Z) { r12 = _cfg_rd16((r12 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r12, r3, N, Z, C, V); }
    if (!Z) { goto L_00111a50; }
    r1 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 5u));
L_00111a48:;
    r0 = (r4) + ((r0 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00111a50:;
    r2 = (r4) + ((r2 << 2u));
    r12 = _cfg_rd8((r2 + 0x94u));
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (Z) { r12 = _cfg_rd8((r2 + 0x95u)); }
    if (Z) { (void)_cfg_sub_f(r12, r6, N, Z, C, V); }
    if (Z) { r2 = _cfg_rd16((r2 + 0x96u)); }
    if (Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { goto L_00111a84; }
    r1 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00111a84:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_00111a14; }
L_00111a90:;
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


// DECOMP_FUNC(0x00125c10, 324)
extern "C" u32 func_00125c10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = 0x43da28u;
    r5 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00125d48; }
L_00125c2c:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00125c68; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x4b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125c68; }
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r0 + 0xacu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00125d34; }
L_00125c68:;
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00125cd0; }
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00125d3c; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x4b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125d3c; }
    r0 = (r5) + ((r4 << 1u));
    r8 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r8 + 0xacu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00125d34; }
    r0 = _cfg_rd16s((r8 + 0xaeu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00125d34; }
    r0 = _cfg_rd16s((r8 + 0xaeu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00125d34; }
L_00125cd0:;
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00125d3c; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x4b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125d3c; }
    r0 = (r5) + ((r4 << 1u));
    r6 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r6 + 0xacu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00125d34; }
    r0 = _cfg_rd16s((r6 + 0xaeu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00125d34; }
    r0 = _cfg_rd16s((r6 + 0xaeu));
    r0 = func_002af060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00125d3c; }
L_00125d34:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00125d3c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00125c2c; }
L_00125d48:;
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

// DECOMP_FUNC(0x00128ff0, 328)
extern "C" u32 engine_func_00128ff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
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
    r5 = r3;
    r6 = r2;
    r8 = r0;
    r9 = r1;
    r10 = _cfg_rd32((sp + 0x28u));
    r0 = r1;
    r0 = engine_func_00128f34(r0, r1, r2, r3);
    r4 = r0;
    r7 = 0x0u;
    r0 = r9;
    r0 = engine_func_00128f44(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00129068; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129068; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129048; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129068; }
L_00129048:;
    r1 = r10;
    r0 = r9;
    r0 = engine_func_00128f58(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00129080; }
    goto L_00129070;
L_00129068:;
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
L_00129070:;
    r1 = r10;
    r0 = r9;
    r0 = engine_func_0013a5dc(r0, r1, r2, r3);
    r7 = r0;
L_00129080:;
    r0 = r6;
    r0 = engine_func_002bd448(r0, r1, r2, r3);
    _cfg_wr32(r6, r11);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x4u), r1);
    _cfg_wr8((r6 + 0x10u), r0);
    if (!Z) { r0 = (r7) + (0x20u); }
    if (!Z) { _cfg_wr32((r6 + 0x8u), r0); }
    r0 = _cfg_rd32((r8 + 0x68u));
    r1 = r6;
    r0 = engine_func_001564f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r5; }
    if (!Z) { r0 = engine_func_002bd448(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129118; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r4);
    r0 = engine_func_00128ec0(r0, r1, r2, r3);
    r1 = r0;
    r0 = r11;
    r0 = (r0) + (r1);
    _cfg_wr32(r5, r0);
    r2 = _cfg_rd32((r4 + 0x8u));
    r4 = (r4 + 0x8u);
    r1 = 0x1u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r0) - (r2);
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr8((r5 + 0x10u), r1);
    if (!Z) { r0 = (r7) + (0x26u); }
    if (!Z) { _cfg_wr32((r5 + 0x8u), r0); }
    r0 = _cfg_rd32((r8 + 0x68u));
    r1 = r5;
    r0 = engine_func_001564f8(r0, r1, r2, r3);
L_00129118:;
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd32((r8 + 0x68u));
    r3 = r5;
    r2 = r6;
    r1 = r9;
    r0 = engine_func_00129404(r0, r1, r2, r3);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x001df688, 328)
extern "C" u32 __h18_lift_001df688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001df688");
extern "C" u32 __h18_lift_001df688(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32(r0);
    r0 = 0x0u;
L_001df698:;
    r2 = _cfg_rd32((r4 + 0xcu));
    r12 = _cfg_rd32((r4 + 0x4u));
    r2 = (r2) - (r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r3 = _cfg_rd32((r4 + 0x8u)); }
    if (N != V) { r2 = (r2) + (r3); }
    r3 = (r5) + ((r0 << 2u));
    r12 = _cfg_rd32((r12 + (r2 << 2u)));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    _cfg_wr32((r3 + 0xcu), r12);
    r12 = _cfg_rd32((r4 + 0x4u));
    r6 = _cfg_rd32((r4 + 0x18u));
    r7 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32((r12 + (r2 << 2u)));
    r2 = r2 + (r6 * r7);
    _cfg_wr32((r3 + 0x24u), r2);
    if (N != V) { goto L_001df698; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    _cfg_wr32((r4 + 0xcu), r0);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((r4 + 0xcu), r0); }
    r0 = _cfg_rd16(r1);
    r0 = (r0) & (0x8000u);
    r0 = (((r0 >> 15u)) >= 32u ? 0u : ((r0) >> (((r0 >> 15u)) & 31u)));
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x100u, N, Z, C, V);
    if (!Z) { goto L_001df740; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001df79c; }
    r1 = 0x178fbcu;
    r0 = r5;
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001df740:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (!Z) { goto L_001df770; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001df79c; }
    r1 = 0x17f5bcu;
    r0 = r5;
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001df770:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x400u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x1cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r4 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001df79c; }
    r1 = 0x1729bcu;
    r0 = r5;
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001df79c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ad1d8, 336)
extern "C" u32 __h18_lift_001ad1d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ad1d8");
extern "C" u32 __h18_lift_001ad1d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x2e1u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r3 = 0x1u;
    r2 = _cfg_rd8s((r2 + r0));
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (N == V) { r1 = 0x4u; }
    if (N == V) { _cfg_wr8((r0 + 0x2e1u), r1); }
    if (N == V) { goto L_001ad304; }
    r12 = (r2) + (0x1u);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { r5 = (r2) + ((r2 << 4u)); }
    if (N != V) { r12 = (r1) + ((r5 << 2u)); }
    if (N == V) { goto L_001ad304; }
L_001ad20c:;
    r6 = (r2) + (r3);
    r4 = _cfg_rd32((r12 + 0x10u));
    r6 = (r6) + ((r6 << 4u));
    r6 = (r1) + ((r6 << 2u));
    r6 = _cfg_rd32((r6 + 0x10u));
    r4 = (r6) - (r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x314u), r4);
    if (Z || (N != V)) { goto L_001ad30c; }
    r3 = (r3) + (r2);
    r2 = (r0) + ((r5 << 2u));
    r1 = (r3) + ((r3 << 4u));
    r12 = _cfg_rd32((r2 + 0x10u));
    r1 = (r0) + ((r1 << 2u));
    r4 = _cfg_rd8((r2 + 0x34u));
    r6 = _cfg_rd32((r1 + 0x10u));
    r5 = _cfg_rd8((r1 + 0x34u));
    r12 = (r6) - (r12);
    r4 = (r5) - (r4);
    s[1] = r12;
    s[0] = r4;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x210u), s[2]);
    r12 = _cfg_rd32((r2 + 0x10u));
    r4 = _cfg_rd32((r1 + 0x10u));
    r5 = _cfg_rd8((r2 + 0x35u));
    r6 = _cfg_rd8((r1 + 0x35u));
    r12 = (r4) - (r12);
    s[1] = r12;
    r4 = (r6) - (r5);
    s[0] = r4;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x214u), s[2]);
    r12 = _cfg_rd32((r2 + 0x10u));
    r4 = _cfg_rd8((r2 + 0x36u));
    r2 = _cfg_rd32((r1 + 0x10u));
    r5 = _cfg_rd8((r1 + 0x36u));
    r2 = (r2) - (r12);
    r12 = (r5) - (r4);
    s[0] = r2;
    s[1] = r12;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x218u), s[2]);
    r2 = _cfg_rd8((r1 + 0x34u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r0 + 0x23cu), s[0]);
    r2 = _cfg_rd8((r1 + 0x35u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r0 + 0x240u), s[0]);
    r1 = _cfg_rd8((r1 + 0x36u));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r0 + 0x244u), s[0]);
    _cfg_wr8((r0 + 0x2e1u), r3);
L_001ad304:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_001ad30c:;
    r3 = (r3) + (0x1u);
    r4 = (r2) + (r3);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001ad20c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001270c4, 348)
extern "C" u32 __h18_lift_001270c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001270c4");
extern "C" u32 __h18_lift_001270c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r10 = r1;
    r11 = r0;
    r4 = _cfg_rd32((sp + 0x68u));
    r7 = r3;
    { u32 _a = (sp + 0x60u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00146284(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0012717c; }
    r1 = 0x130u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_0014636c(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0012717c; }
    _cfg_wr32((sp + 0x24u), r10);
    r10 = 0x0u;
    r0 = 0x1u;
    r1 = (sp) + (0x30u);
    _cfg_wr32((sp + 0x28u), r10);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x44e650u;
    _cfg_wr32((sp + 0x34u), r0);
    r3 = 0xcu;
    lr = (sp) + (0x18u);
    r1 = _cfg_rd32((r1 + 0x10u));
    _cfg_wr32((sp + 0x14u), r3);
    r2 = r10;
    _cfg_wr32((sp + 0x38u), r1);
    r1 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x10u), r4);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    lr = (sp) + (0x8u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r12 = 0x2u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x3u;
    r1 = (sp) + (0x28u);
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002b5d70(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00127188; }
    goto L_001271e8;
L_0012717c:;
    r0 = 0xd8604659u;
L_00127180:;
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
L_00127188:;
    _cfg_wr32((sp + 0x20u), r10);
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32((sp + 0x28u));
    r1 = (sp) + (0x20u);
    r3 = _cfg_rd32((r0 + 0x3cu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_001271e8; }
    r4 = (sp) + (0x20u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    r3 = r6;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_00145e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_001271e8; }
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001271e8:;
    r0 = (r4) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { _cfg_wr32(r11, r5); }
    if (N == V) { goto L_00127180; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x30u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0x3cu);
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

// DECOMP_FUNC(0x00131548, 348)
extern "C" u32 __h18_lift_00131548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00131548");
extern "C" u32 __h18_lift_00131548(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r7 = r1;
    r10 = r2;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r0 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_00131688; }
L_00131570:;
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((r0 + 0x318u));
    r0 = _cfg_rd32(sp);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 4u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013166c; }
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r11 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (!C || Z) { goto L_0013166c; }
L_001315b8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd8((r0 + (r9 << 6u)));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (!Z) { goto L_00131660; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4cu));
    r0 = _cfg_rd32((r0 + (r9 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00131660; }
L_00131600:;
    r0 = (r4) + ((r4 << 2u));
    r5 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, r10, N, Z, C, V); }
    if (!Z) { goto L_00131654; }
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00131638; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00131654; }
L_00131638:;
    r0 = _cfg_rd16((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00131694; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00131694; }
L_00131654:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00131600; }
L_00131660:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, r11, N, Z, C, V);
    if (!C) { goto L_001315b8; }
L_0013166c:;
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((r0 + 0x310u));
    r0 = _cfg_rd32(sp);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z && (N == V)) { goto L_00131570; }
L_00131688:;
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
L_00131694:;
    r0 = (r4) + ((r4 << 2u));
    sp = (sp) + (0x1cu);
    r0 = (r6) + ((r0 << 5u));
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

// DECOMP_FUNC(0x001a7fa4, 352)
extern "C" u32 __h18_lift_001a7fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a7fa4");
extern "C" u32 __h18_lift_001a7fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r6 + 0x23u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_001a7ff4; case 1u: goto L_001a7ffc; case 2u: goto L_001a8014; case 3u: goto L_001a800c; case 4u: goto L_001a8004; case 5u: goto L_001a7fec; default: break; } }
    goto L_001a8014;
L_001a7fec:;
    r1 = 0x1u;
    goto L_001a8018;
L_001a7ff4:;
    r1 = 0x2u;
    goto L_001a8018;
L_001a7ffc:;
    r1 = 0x3u;
    goto L_001a8018;
L_001a8004:;
    r1 = 0x4u;
    goto L_001a8018;
L_001a800c:;
    r1 = 0x5u;
    goto L_001a8018;
L_001a8014:;
    r1 = 0x0u;
L_001a8018:;
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001a8048; case 1u: goto L_001a8050; case 2u: goto L_001a8068; case 3u: goto L_001a8060; case 4u: goto L_001a8058; case 5u: goto L_001a8040; default: break; } }
    goto L_001a8068;
L_001a8040:;
    r0 = 0x1u;
    goto L_001a806c;
L_001a8048:;
    r0 = 0x2u;
    goto L_001a806c;
L_001a8050:;
    r0 = 0x3u;
    goto L_001a806c;
L_001a8058:;
    r0 = 0x4u;
    goto L_001a806c;
L_001a8060:;
    r0 = 0x5u;
    goto L_001a806c;
L_001a8068:;
    r0 = 0x0u;
L_001a806c:;
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001a8094; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x24u));
    r0 = _cfg_rd16((r0 + 0x24u));
    r0 = (r2) - (r0);
L_001a8094:;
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
    if (N == V) { goto L_001a80c4; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_001a80c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001a80c4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_001a80c0; }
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
    r0 = (r5) - (r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001edfb4, 352)
extern "C" u32 __h18_lift_001edfb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001edfb4");
extern "C" u32 __h18_lift_001edfb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    r8 = r3;
    r0 = _cfg_rd32(r1);
    r7 = _cfg_rd32((sp + 0x20u));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N == V) { r0 = 0x4u; }
    if (N == V) { _cfg_wr32(r1, r0); }
    if (N != V) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_001ee0fc; }
L_001edfe8:;
    r0 = _cfg_rd32(r6);
    r1 = (r0) + (r4);
    r0 = (r5) + ((r0 << 3u));
    r1 = (r5) + ((r1 << 3u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r1) - (r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r2, r0);
    r0 = _cfg_rd32(r6);
    if (Z || (N != V)) { goto L_001ee100; }
    r0 = _cfg_rd8((r5 + (r0 << 3u)));
    r0 = __h18_call_00200b1c(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (r4);
    r0 = _cfg_rd8((r5 + (r0 << 3u)));
    r0 = __h18_call_00200b1c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    s[1] = _cfg_rd32((r9 + 0x20u));
    s[2] = _cfg_rd32((r0 + 0x20u));
    r2 = (r1) + (r4);
    r1 = (r5) + ((r1 << 3u));
    r2 = (r5) + ((r2 << 3u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_rd32((r2 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    r1 = (r2) - (r1);
    s[0] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    _cfg_wr32(r8, s[0]);
    r1 = _cfg_rd32(r6);
    s[1] = _cfg_rd32((r9 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    r2 = (r1) + (r4);
    r1 = (r5) + ((r1 << 3u));
    r2 = (r5) + ((r2 << 3u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = (r2) - (r1);
    s[1] = r1;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r8 + 0x4u), s[1]);
    r1 = _cfg_rd32(r6);
    s[0] = _cfg_rd32((r9 + 0x28u));
    s[1] = _cfg_rd32((r0 + 0x28u));
    r2 = (r1) + (r4);
    r1 = (r5) + ((r1 << 3u));
    r3 = (r5) + ((r2 << 3u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r1 = (r1) - (r2);
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x8u), s[2]);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32(r7, r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r7 + 0x4u), r1);
    r0 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r7 + 0x8u), r0);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (r4);
    _cfg_wr32(r6, r0);
L_001ee0fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_001ee100:;
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001edfe8; }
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

// DECOMP_FUNC(0x001f48f4, 352)
extern "C" u32 __h18_lift_001f48f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f48f4");
extern "C" u32 __h18_lift_001f48f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x0u;
    r6 = r1;
    r4 = r8;
    r10 = 0x5u;
    r7 = (r1) - (0x6u);
L_001f4910:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f4a40; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f4a40; }
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = (r0 << 21u);
    (void)_cfg_sub_f(r10, (r1 >> 27u), N, Z, C, V);
    if (!Z) { goto L_001f4a40; }
    _cfg_logic_f((r0) & (0xf0000u), N, Z);
    if (Z) { goto L_001f4980; }
    r1 = (r0 << 16u);
    (void)_cfg_sub_f(r6, (r1 >> 27u), N, Z, C, V);
    if (!Z) { goto L_001f4a40; }
    r0 = (r0 << 12u);
    r9 = 0x0u;
    r0 = (r0 >> 28u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001f4a2c; case 1u: goto L_001f4a10; case 2u: goto L_001f4a18; case 3u: goto L_001f4a20; case 4u: goto L_001f4a28; default: break; } }
    goto L_001f4a2c;
L_001f4980:;
    (void)_cfg_sub_f(r7, 0xbu, N, Z, C, V);
    if (!C) { switch (r7) { case 0u: goto L_001f49b8; case 1u: goto L_001f49b8; case 2u: goto L_001f4a40; case 3u: goto L_001f4a40; case 4u: goto L_001f4a40; case 5u: goto L_001f49c4; case 6u: goto L_001f49d0; case 7u: goto L_001f49dc; case 8u: goto L_001f49e8; case 9u: goto L_001f49f4; case 10u: goto L_001f4a00; default: break; } }
    goto L_001f4a40;
L_001f49b8:;
    _cfg_logic_f((r0) & (0x100000u), N, Z);
    if (!Z) { goto L_001f4a08; }
    goto L_001f4a40;
L_001f49c4:;
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (!Z) { goto L_001f4a08; }
    goto L_001f4a40;
L_001f49d0:;
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_001f4a08; }
    goto L_001f4a40;
L_001f49dc:;
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (!Z) { goto L_001f4a08; }
    goto L_001f4a40;
L_001f49e8:;
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (!Z) { goto L_001f4a08; }
    goto L_001f4a40;
L_001f49f4:;
    _cfg_logic_f((r0) & (0x10000000u), N, Z);
    if (!Z) { goto L_001f4a08; }
    goto L_001f4a40;
L_001f4a00:;
    _cfg_logic_f((r0) & (0x20000000u), N, Z);
    if (Z) { goto L_001f4a40; }
L_001f4a08:;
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
L_001f4a10:;
    r9 = 0x5u;
    goto L_001f4a2c;
L_001f4a18:;
    r9 = 0x1u;
    goto L_001f4a2c;
L_001f4a20:;
    r9 = 0x3u;
    goto L_001f4a2c;
L_001f4a28:;
    r9 = 0x4u;
L_001f4a2c:;
    r1 = r9;
    r0 = r8;
    r0 = __h18_call_002992d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = r9; }
L_001f4a40:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001f4910; }
    r0 = r8;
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

// DECOMP_FUNC(0x0010a1d4, 360)
extern "C" u32 engine_func_0010a1d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4650a0u;
    r0 = _cfg_rd32((r5 + 0x18u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0010a21c; }
    r0 = (r5) + (0x18u);
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a21c; }
    r0 = func_0011c5e0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4e3be8u;
    r0 = func_0011c71c(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x11c750u;
    r0 = r0;
    r0 = (r5) + (0x18u);
    r0 = r0;
L_0010a21c:;
    r0 = 0x4e3be8u;
    r4 = (r0) + (0xcu);
    _cfg_wr32(r5, r0);
    r0 = 0x0u;
    r0 = r0;
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = _cfg_rd32(r5);
    r2 = 0x91u;
    r1 = 0x28u;
    r0 = func_00128574(r0, r1, r2, r3);
    r0 = 0x4e3c58u;
    r1 = 0x7cu;
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r1 = 0x4e3c48u;
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr16((r1 + 0xcu), r0);
    _cfg_wr16((r1 + 0xeu), r0);
    _cfg_wr32((r5 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014c168, 360)
extern "C" u32 __h18_lift_0014c168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c168");
extern "C" u32 __h18_lift_0014c168(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r5 = r2;
    r10 = _cfg_rd32((sp + 0x60u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r3;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32(r6);
    r1 = r11;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0014c1c8; }
    r3 = r10;
    r2 = r4;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_00150c30(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0014c298; }
L_0014c1c8:;
    r2 = 0x1u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r2 = _cfg_rd8((sp + 0x14u));
    r0 = (sp) + (0x8u);
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014c1f8; }
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0014c29c; }
L_0014c1f8:;
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_001521b0(r0, r1, r2, r3);
    r7 = r0;
    r8 = (r0) + (0x20u);
    r0 = _cfg_rd32(r4);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3b98(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    r0 = __h18_call_002c3b88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, r4, N, Z, C, V);
    r1 = (r0) + (r9);
    if (!C || Z) { r0 = (r4) + (r8); }
    if (!C || Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (C && !Z) { goto L_0014c298; }
    r0 = 0x56574943u;
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x20u), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x20u;
    r0 = r4;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r4 = (r4) + (0x20u);
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_001521d8(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r3 = r7;
    r2 = r4;
    r1 = r11;
    r0 = r6;
    r0 = __h18_call_002a7c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0014c2a4; }
L_0014c298:;
    r0 = 0x0u;
L_0014c29c:;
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
L_0014c2a4:;
    r2 = r4;
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0014c3ac(r0, r1, r2, r3);
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_002a4db0(r0, r1, r2, r3);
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
}

// DECOMP_FUNC(0x0015f308, 360)
extern "C" u32 __h18_lift_0015f308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f308");
extern "C" u32 __h18_lift_0015f308(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r7 = r3;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015f430; }
    { u32 _b = r5;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd16((r5 + 0x12u));
    r0 = (r2) + (0xec000000u);
    (void)_cfg_sub_f(r0, 0x8000000u, N, Z, C, V);
    if (C) { goto L_0015f42c; }
    r0 = 0x131au;
    r12 = r2;
    r0 = _cfg_rd16((r0 + r6));
    r0 = (r0) & (0x1u);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r6) + ((r0 << 5u));
    r0 = (r0) + ((r8 << 2u));
    r0 = (r0) + (0x1000u);
    r6 = _cfg_rd32((r0 + 0xb0u));
    r0 = _cfg_rd32((r6 + 0xb4u));
    r0 = ((r0) & 0xFFFFu);
    _cfg_logic_f((r0) & (0xcu), N, Z);
    if (!Z) { goto L_0015f384; }
    r3 = (r0) & (0x3u);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r12 = (r2) + (r4); }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { r12 = (r12) + ((r4 << 1u)); }
L_0015f384:;
    r3 = (((r0 << 28u)) >= 32u ? 0u : ((r3) << (((r0 << 28u)) & 31u)));
    r8 = 0x1u;
    (void)_cfg_sub_f(r8, (r3 >> 30u), N, Z, C, V);
    if (!Z) { goto L_0015f3a8; }
    r9 = (r0) & (0x3u);
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (Z) { r12 = (r12) + ((r4 << 1u)); }
    (void)_cfg_sub_f(r9, 0x2u, N, Z, C, V);
    if (Z) { r12 = (r12) + ((r4 << 2u)); }
L_0015f3a8:;
    r9 = 0x2u;
    (void)_cfg_sub_f(r9, (r3 >> 30u), N, Z, C, V);
    if (Z) { r0 = (r0) & (0x3u); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0015f3d8; }
    r9 = 0x92492493u;
    r0 = (r4) + (0xdu);
    r3 = 0x0u;
    { u64 _p = ((static_cast<u64>(r0) << 32) | static_cast<u64>(r3)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r0))); r3 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r3, (_cfg_asr32(r0, 3u)) >= 32u ? 31u : (_cfg_asr32(r0, 3u)));
    r0 = (r3) - (_cfg_asr32(r0, 31u));
    r12 = (r12) + ((r0 << 3u));
L_0015f3d8:;
    (void)_cfg_sub_f(r12, 0x14000000u, N, Z, C, V);
    if (!C || Z) { goto L_0015f42c; }
    (void)_cfg_sub_f(r12, 0x1c000000u, N, Z, C, V);
    if (C && !Z) { goto L_0015f42c; }
    r0 = (r2) + (0xc000000u);
    r3 = (r7) + ((r7 << 2u));
    r9 = (r6) + (0x4u);
    r2 = _cfg_ror32(r2, _cfg_ror32(r4, 16u));
    r4 = (r9) + ((r3 << 2u));
    r3 = (r4) + (0x48u);
    r0 = _cfg_ror32(r0, _cfg_ror32(r0, 16u));
    _cfg_wr16((r4 + 0x58u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015f434; }
    r0 = (r4) + (0x50u);
    r0 = __h18_call_002bd9ec(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x56u), r8);
    /* nop/hint */
    goto L_0015f440;
L_0015f42c:;
    r0 = 0x0u;
L_0015f430:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0015f434:;
    r0 = _cfg_rd16((r4 + 0x56u));
    r0 = (r0) & ~(0xffu);
    _cfg_wr16((r4 + 0x56u), r0);
L_0015f440:;
    r0 = _cfg_rd16((r9 + 0x46u));
    r0 = (r0) | (((r7 >= 32u) ? 0u : (r8 << (r7 & 31u))));
    _cfg_wr16((r9 + 0x46u), r0);
    r0 = _cfg_rd8((r5 + 0x10u));
    _cfg_wr8((r4 + 0x57u), r0);
    r0 = _cfg_rd32(r6);
    r0 = (r0) | (0x80000u);
    _cfg_wr32(r6, r0);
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
    return r0;
}

// DECOMP_FUNC(0x001417b8, 364)
extern "C" u32 engine_func_001417b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_logic_f((r2) & (0x1u), N, Z);
    sp = (sp) - (0x2cu);
    r7 = r0;
    r8 = r2;
    r4 = r1;
    if (Z) { goto L_001417f8; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = engine_func_002aca0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r0;
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141910; }
L_001417f8:;
    _cfg_logic_f((r8) & (0xcu), N, Z);
    if (Z) { goto L_0014190c; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr8((sp + 0x19u), r0);
    r0 = (~(0x0u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r7 + 0x4u));
    r2 = sp;
    r1 = r4;
    r0 = engine_func_0014d448(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x0u; }
    if (!Z) { r9 = sp; }
    if (Z) { goto L_00141910; }
L_00141848:;
    r0 = (r9) + ((r6 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00141900; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = engine_func_002aca0c(r0, r1, r2, r3);
    r2 = _cfg_rd32(r7);
    r1 = r0;
    r0 = r7;
    r2 = _cfg_rd32((r2 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_logic_f((r8) & (0xcu), N, Z);
    r1 = r0;
    if (Z) { goto L_00141888; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141918; }
L_00141888:;
    _cfg_logic_f((r8) & (0x8u), N, Z);
    if (Z) { goto L_00141900; }
    r0 = (sp) + (0x1cu);
    r0 = engine_func_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x1cu);
    /* nop */
    r0 = engine_func_002ac864(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_00141918; }
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00141900; }
L_001418c0:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { goto L_00141918; }
    r0 = (r5) + ((r4 << 3u));
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00141918; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r7;
    r0 = engine_func_002aac10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00141918; }
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_001418c0; }
L_00141900:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (!C) { goto L_00141848; }
L_0014190c:;
    r0 = 0x1u;
L_00141910:;
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00141918:;
    sp = (sp) + (0x2cu);
    r0 = 0x0u;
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
