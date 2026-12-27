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

extern "C" u32 __h18_call_0010f564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0010f564"); // 0x0010f564
extern "C" u32 __h18_call_0010f5b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f5b8"); // 0x0010f5b8
extern "C" u32 __h18_call_0010fdc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0010fdc0"); // 0x0010fdc0
extern "C" u32 __h18_call_0010fe28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fe28"); // 0x0010fe28
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c5fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5fbc"); // 0x002c5fbc


extern "C" u32 __h18_call_001537c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001537c4"); // 0x001537c4
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00


extern "C" u32 __h18_call_0010aec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ComWin_GetResult"); // 0x0010aec8
extern "C" u32 __h18_call_001130bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001130bc"); // 0x001130bc
extern "C" u32 __h18_call_0011d020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d020"); // 0x0011d020
extern "C" u32 __h18_call_002c50d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c50d0"); // 0x002c50d0
extern "C" u32 __h18_call_002c52f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c52f0"); // 0x002c52f0



extern "C" u32 __h18_call_0010ba7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ba7c"); // 0x0010ba7c
extern "C" u32 __h18_call_0010e550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010e550"); // 0x0010e550
extern "C" u32 __h18_call_00110058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110058"); // 0x00110058
extern "C" u32 __h18_call_0011007c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011007c"); // 0x0011007c
extern "C" u32 __h18_call_00110258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110258"); // 0x00110258
extern "C" u32 __h18_call_00110d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00110d88"); // 0x00110d88
extern "C" u32 __h18_call_00111090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00111090"); // 0x00111090
extern "C" u32 __h18_call_00113208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00113208"); // 0x00113208
extern "C" u32 __h18_call_00113318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00113318"); // 0x00113318
extern "C" u32 __h18_call_00113708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00113708"); // 0x00113708
extern "C" u32 __h18_call_00115bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00115bd0"); // 0x00115bd0
extern "C" u32 __h18_call_00117970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00117970"); // 0x00117970
extern "C" u32 __h18_call_00117ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("titleDbgBg_func_00117ca4"); // 0x00117ca4
extern "C" u32 __h18_call_00118e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00118e3c"); // 0x00118e3c
extern "C" u32 __h18_call_00118f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00118f6c"); // 0x00118f6c
extern "C" u32 __h18_call_0011913c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0011913c"); // 0x0011913c
extern "C" u32 __h18_call_001191e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001191e8"); // 0x001191e8
extern "C" u32 __h18_call_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011a244"); // 0x0011a244
extern "C" u32 __h18_call_00120f38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120f38"); // 0x00120f38
extern "C" u32 __h18_call_00120f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120f40"); // 0x00120f40
extern "C" u32 __h18_call_00120f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120f48"); // 0x00120f48
extern "C" u32 __h18_call_001294a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001294a8"); // 0x001294a8
extern "C" u32 __h18_call_00132f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00132f74"); // 0x00132f74
extern "C" u32 __h18_call_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138f5c"); // 0x00138f5c
extern "C" u32 __h18_call_002bdd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdd1c"); // 0x002bdd1c
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002bf8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf8d4"); // 0x002bf8d4
extern "C" u32 __h18_call_002bfcb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bfcb4"); // 0x002bfcb4
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
extern "C" u32 __h18_call_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bff9c"); // 0x002bff9c
extern "C" u32 __h18_call_002bffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bffac"); // 0x002bffac
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c00e8"); // 0x002c00e8
extern "C" u32 __h18_call_002c0110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0110"); // 0x002c0110
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0ee0"); // 0x002c0ee0
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c35d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c35d4"); // 0x002c35d4
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c3724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3724"); // 0x002c3724
extern "C" u32 __h18_call_002c3734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3734"); // 0x002c3734
extern "C" u32 __h18_call_002c37b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c37b4"); // 0x002c37b4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3c18"); // 0x002c3c18
extern "C" u32 __h18_call_002c4000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4000"); // 0x002c4000
extern "C" u32 __h18_call_002c5094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5094"); // 0x002c5094
extern "C" u32 __h18_call_002c50d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c50d0"); // 0x002c50d0
extern "C" u32 __h18_call_002c5188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5188"); // 0x002c5188
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c522c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c522c"); // 0x002c522c
extern "C" u32 __h18_call_002c52f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c52f0"); // 0x002c52f0
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c


extern "C" u32 ComWin_SetState(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010a70c
extern "C" u32 engine_func_0010a1d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010a1d4
extern "C" u32 engine_func_00110910(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00110910
extern "C" u32 engine_func_00111aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00111aa0
extern "C" u32 engine_func_00128098(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128098
extern "C" u32 engine_func_00138208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138208
extern "C" u32 engine_func_0014d908(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d908
extern "C" u32 engine_func_002c4000(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4000
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 func_0010df94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010df94
extern "C" u32 func_0010fb34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fb34
extern "C" u32 func_0010fbe8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fbe8
extern "C" u32 func_002c3618(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3618
extern "C" u32 func_002c3714(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3714
extern "C" u32 func_002c6bf4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c6bf4
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c5188(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5188
extern "C" u32 ui_func_002c5218(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5218


// Direct branch encodings stay as raw ARM words to preserve their code-bin displacement.
// Literal-pool words after each terminal return are retained as data.

// DECOMP_FUNC(0x00102338, 52)
extern "C" u32 __h18_lift_00102338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00102338");
extern "C" u32 __h18_lift_00102338(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x42ab78u;
    r5 = 0x42ab78u;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (C) { goto L_00102360; }
L_0010234c:;
    r0 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { goto L_0010234c; }
L_00102360:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0010236c, 84)
extern "C" u32 crt_func_0010236c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002c6bf4(0x0u, 0x4000026u, a2, a3);
    u32 t1 = engine_func_00138208(0x0u, 0x0u, 0u, 0u);
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((t0 + 0x4u)) = static_cast<u32>(t2);
    u32 t3 = engine_func_0014d908(0x0u, 0x0u, 0u, 0u);
    *reinterpret_cast<u32*>((t0 + 0xcu)) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x001023e0, 88)
extern "C" u32 __h18_lift_001023e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_001023e0");
extern "C" u32 __h18_lift_001023e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0011007c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00102428; }
    r1 = 0x44e360u;
    r0 = 0x1u;
    r4 = (r4) & ~(0x7u);
    _cfg_wr8((r1 + 0x3u), r0);
    r0 = 0x4c641cu;
    r1 = 0x100u;
    r0 = __h18_call_001294a8(r0, r1, r2, r3);
    r2 = 0xfu;
    r1 = r4;
    r0 = 0x300u;
    r0 = __h18_call_00110258(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0010242c; }
L_00102428:;
    r0 = 0x0u;
L_0010242c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102634, 68)
extern "C" u32 __h18_lift_00102634(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00102634");
extern "C" u32 __h18_lift_00102634(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010266c; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0010266c; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010266c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_002c52f0(r0, r1, r2, r3);
L_0010266c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102678, 76)
extern "C" u32 __h18_lift_00102678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00102678");
extern "C" u32 __h18_lift_00102678(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001026b0; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001026b0; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001026b0; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x1u;
    r0 = __h18_call_002c52f0(r0, r1, r2, r3);
L_001026b0:;
    r0 = 0x400u;
    r0 = __h18_call_002c522c(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001026c4, 96)
extern "C" u32 __h18_lift_001026c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001026c4");
extern "C" u32 __h18_lift_001026c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001026e8; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c5188(r0, r1, r2, r3);
L_001026e8:;
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00102714; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00102714; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (Z) { r0 = __h18_call_002c50d0(r0, r1, r2, r3); }
L_00102714:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102724, 60)
extern "C" u32 __h18_lift_00102724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00102724");
extern "C" u32 __h18_lift_00102724(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00102754; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00102754; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r0 = __h18_call_002c50d0(r0, r1, r2, r3); }
L_00102754:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102760, 96)
extern "C" u32 __h18_lift_00102760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00102760");
extern "C" u32 __h18_lift_00102760(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001027b0; }
    r4 = 0x446db0u;
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001027b0; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001027a0; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c5188(r0, r1, r2, r3);
L_001027a0:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (Z) { r0 = __h18_call_002c5094(r0, r1, r2, r3); }
L_001027b0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001027c0, 80)
extern "C" u32 __h18_lift_001027c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001027c0");
extern "C" u32 __h18_lift_001027c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x446db0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001027f0; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001027f0; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r0 = __h18_call_002c5094(r0, r1, r2, r3); }
L_001027f0:;
    /* nop */
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x410u; }
    if (Z) { r0 = __h18_call_002c522c(r0, r1, r2, r3); }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102810, 56)
extern "C" u32 __h18_lift_00102810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00102810");
extern "C" u32 __h18_lift_00102810(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0010283c; }
    r0 = 0x446db0u;
    r1 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010283c; }
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0010ba7c(r0, r1, r2, r3); }
L_0010283c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103484, 68)
extern "C" u32 func_00103484(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4e1f68u + 0x184u);
    u32 t1 = engine_func_00111aa0(t0, a1, a2, a3);
    if (t1 != 0x0u) {
        u32 t2 = func_0010df94(t1, 0u, 0u, 0u);
        u32 t3 = (0x4e1f68u + 0x184u);
        u32 t4 = engine_func_00110910(t3, 0u, 0u, 0u);
    }
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4e3154u + 0x15u)));
    u32 t6 = (t5 != 0x0u) ? (0x1u) : (t5);
    if (t5 != 0x0u) { *reinterpret_cast<u8*>((0x4e3154u + 0x16u)) = static_cast<u8>(t6); }
    return 0x4e3154u;
}

// DECOMP_FUNC(0x001035d4, 12)
extern "C" volatile f32* func_001035d4() {
    return reinterpret_cast<volatile f32*>(0x00464b40);
}

// DECOMP_FUNC(0x00103744, 16)
extern "C" u32 func_00103744() {
    return static_cast<u32>(*reinterpret_cast<const volatile s8*>(0x00446fd0));
}

// DECOMP_FUNC(0x00103754, 12)
extern "C" f32* func_00103754() {
    return reinterpret_cast<f32*>(0x00464b4c);
}

// DECOMP_FUNC(0x00103760, 12)
extern "C" f32* func_00103760() {
    return reinterpret_cast<f32*>(0x00464b3c);
}

// DECOMP_FUNC(0x00103ba0, 104)
extern "C" u32 __h18_lift_00103ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00103ba0");
extern "C" u32 __h18_lift_00103ba0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00103bf8; }
    r0 = 0x446db0u;
    r0 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103bf8; }
    r0 = 0x1u;
    r0 = __h18_call_002c37b4(r0, r1, r2, r3);
    r4 = 0x44ea00u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x528u), r1);
    r0 = __h18_call_002bdd1c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c3734(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3c18(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
L_00103bf8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103c20, 52)
extern "C" u32 __h18_lift_00103c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00103c20");
extern "C" u32 __h18_lift_00103c20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c3724(r0, r1, r2, r3);
    r0 = __h18_call_002c4000(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00103c48; }
    r1 = 0x465228u;
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
L_00103c48:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103c70, 76)
extern "C" u32 __h18_lift_00103c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00103c70");
extern "C" u32 __h18_lift_00103c70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4d9758u;
    r0 = 0x0u;
    s[0] = 0x0u;
    r2 = r0;
    r12 = 0xffu;
L_00103c84:;
    r1 = (r0) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    r1 = (r3) + ((r1 << 2u));
    r0 = (r0) & (0xffu);
    _cfg_wr32(r1, s[0]);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0x8u), r2);
    _cfg_wr32((r1 + 0xcu), r12);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr8((r1 + 0x10u), r2);
    if (!C) { goto L_00103c84; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103cbc, 16)
extern "C" void func_00103cbc(u32 value) {
    *reinterpret_cast<volatile u32*>(0x004651c0) = value;
}

// DECOMP_FUNC(0x00103ccc, 68)
extern "C" u32 func_00103ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x465210u));
    u32 t1 = (t0 == 0x0u) ? (0x1u) : (t0);
    if (t0 == 0x0u) return t1;
    u32 t2 = func_002c3618(t1, a1, a2, a3);
    u32 t3 = engine_func_002c4000(t2, 0u, 0u, 0u);
    u32 t4 = func_002c3714(t3, 0u, 0u, 0u);
    u32 t5 = (t3 & 0x80000000u);
    if (static_cast<s32>(t5) >= static_cast<s32>(0x0u)) { *reinterpret_cast<u8*>(0x465210u) = static_cast<u8>(0x0u); }
    u32 t6 = (static_cast<s32>(t5) >= static_cast<s32>(0x0u)) ? (0x1u) : (0x0u);
    return t6;
}

// DECOMP_FUNC(0x00103dd4, 16)
extern "C" s32 func_00103dd4() {
    return *reinterpret_cast<const s8*>(0x43e2a8u + 0x2u);
}

// DECOMP_FUNC(0x00103de4, 16)
extern "C" void func_00103de4(u32 value) {
    *reinterpret_cast<volatile u32*>(0x00435e48) = value;
}

// DECOMP_FUNC(0x00103ef8, 28)
extern "C" u32 func_00103ef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    *reinterpret_cast<u32*>((0x4650a0u + 0x10u)) = static_cast<u32>(a0);
    return 0x1u;
}

// DECOMP_FUNC(0x00103f14, 92)
extern "C" u32 __h18_lift_00103f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00103f14");
extern "C" u32 __h18_lift_00103f14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e3cf4u;
    r2 = 0x0u;
    r12 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd32(r0);
L_00103f30:;
    r0 = _cfg_rd32((r4 + (r2 << 3u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103f58; }
L_00103f3c:;
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_logic_f((r1) & (0x80000u), N, Z);
    if (!Z) { r1 = (r1) | (0x200000u); }
    if (!Z) { _cfg_wr32((r0 + 0x1cu), r1); }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103f3c; }
L_00103f58:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00103f30; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103f70, 28)
extern "C" u32 func_00103f70(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(0x464ce8u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x464ce8u + 0x4u)) = static_cast<u32>(0x64u);
    return 0x464ce8u;
}

// DECOMP_FUNC(0x00103f8c, 36)
extern "C" u32 __h18_lift_00103f8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00103f8c");
extern "C" u32 __h18_lift_00103f8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4daec0u;
    r2 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (0x1u) - (r1);
    _cfg_wr32((r0 + 0x10u), r1);
    r3 = (r0) + ((r1 << 2u));
    _cfg_wr32((r3 + 0x8u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00103fb0, 72)
extern "C" u32 __h18_lift_00103fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00103fb0");
extern "C" u32 __h18_lift_00103fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r3 = 0x43e2a8u;
    r2 = 0x22550ffu;
    r1 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r3 + 0x4u));
    r1 = (r1) + (0x1f000u);
    r1 = (r1) + (0x4e0u);
    r12 = (r3) + (0x88u);
    r3 = _cfg_rd32(r1);
    r1 = (r12) + (0x1f400u);
    r1 = (r1) + (0x58u);
    r0 = (r0) + (r3);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C && !Z) { _cfg_wr32(r1, r2); }
    if (!C || Z) { _cfg_wr32(r1, r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00104184, 16)
extern "C" s32 func_00104184() {
    return *reinterpret_cast<const s8*>(0x465210u);
}

// DECOMP_FUNC(0x00104194, 16)
extern "C" s32 func_00104194() {
    return *reinterpret_cast<const s8*>(0x465228u);
}

// DECOMP_FUNC(0x001041a4, 52)
extern "C" u32 __h18_lift_001041a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001041a4");
extern "C" u32 __h18_lift_001041a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0010e550(r0, r1, r2, r3);
    r0 = __h18_call_002c4000(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_001041cc; }
    r1 = 0x465240u;
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
L_001041cc:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010428c, 12)
extern "C" f32* func_0010428c() {
    return reinterpret_cast<f32*>(0x00464b50);
}

// DECOMP_FUNC(0x00104298, 48)
extern "C" u32 func_00104298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    *reinterpret_cast<f32*>(0x4daed8u) = f0;
    *reinterpret_cast<f32*>((0x4daed8u + 0x4u)) = f0;
    *reinterpret_cast<f32*>((0x4daed8u + 0x8u)) = f0;
    *reinterpret_cast<f32*>((0x4daed8u + 0xcu)) = f0;
    *reinterpret_cast<u32*>(0x464c40u) = static_cast<u32>(0x4daed8u);
    return 0x4daed8u;
}

// DECOMP_FUNC(0x00104db0, 28)
extern "C" u32 func_00104db0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x464af0u + 0x4u)));
    u32 t1 = (t0 == 0x2u) ? (0x1u) : (t0);
    u32 t2 = (t0 != 0x2u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00104dcc, 28)
extern "C" u32 func_00104dcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    *reinterpret_cast<u32*>((0x4650a0u + 0xcu)) = static_cast<u32>(a0);
    return 0x1u;
}

// DECOMP_FUNC(0x00104de8, 16)
extern "C" void func_00104de8(u32 val) {
    *reinterpret_cast<u8*>(0x4650e0u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00105070, 16)
extern "C" s32 func_00105070() {
    return *reinterpret_cast<const s8*>(0x465240u);
}

// DECOMP_FUNC(0x00105194, 100)
extern "C" u32 __h18_lift_00105194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105194");
extern "C" u32 __h18_lift_00105194(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00110058(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001051e4; }
    r0 = 0x465198u;
    r0 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001051d8; }
    r0 = 0x4651a4u;
    r0 = __h18_call_00138f5c(r0, r1, r2, r3);
    r0 = 0x4e4138u;
    r0 = __h18_call_002c35d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x2u; }
    if (!Z) { r4 = 0x3u; }
    goto L_001051e4;
L_001051d8:;
    /* nop */
    r0 = __h18_call_002c0ee0(r0, r1, r2, r3);
    r4 = 0x1u;
L_001051e4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00105bac, 112)
extern "C" u32 __h18_lift_00105bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00105bac");
extern "C" u32 __h18_lift_00105bac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0010aec8(r0, r1, r2, r3);
    r4 = 0x4e39e0u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x1bcu), r0);
    r0 = _cfg_rd32((r4 + 0x1ccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00105bf4; }
    r2 = (r4) + (0x1c8u);
    r1 = (~(0x0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    if (Z) { r0 = 0x700u; }
    if (Z) { goto L_00105bf0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x702u; }
    if (!Z) { goto L_00105bf4; }
L_00105bf0:;
    r0 = __h18_call_001130bc(r0, r1, r2, r3);
L_00105bf4:;
    r0 = 0x4e39e0u;
    r0 = _cfg_rd8((r0 + 0x1d0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00105c10; }
    r0 = __h18_call_0011d020(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x1d0u), r0);
L_00105c10:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00105c1c, 40)
extern "C" u32 func_00105c1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>(0x44e0f8u) = static_cast<u8>(0x32u);
    *reinterpret_cast<u8*>((0x44e0f8u + 0x1u)) = static_cast<u8>(0x50u);
    *reinterpret_cast<u8*>((0x44e0f8u + 0x2u)) = static_cast<u8>(0x50u);
    *reinterpret_cast<u8*>((0x44e0f8u + 0x3u)) = static_cast<u8>(0x30u);
    return 0x44e0f8u;
}

// DECOMP_FUNC(0x00105c44, 12)
extern "C" f32* func_00105c44() {
    return reinterpret_cast<f32*>(0x00464b54);
}

// DECOMP_FUNC(0x00105da4, 16)
extern "C" u32 func_00105da4(u32 a0, u32 a1, u32 a2, u32 a3) {
    f32 f0 = *reinterpret_cast<const f32*>((0x4e39e0u + 0x1c4u));
    return 0x4e39e0u;
}

// DECOMP_FUNC(0x00105db4, 24)
extern "C" u32 __h18_lift_00105db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00105db4");
extern "C" u32 __h18_lift_00105db4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    r1 = 0x4e39e0u;
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x174u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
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

// DECOMP_FUNC(0x00105dcc, 16)
extern "C" void func_00105dcc(u32 val) {
    *reinterpret_cast<u8*>(0x464af0u + 0x3u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00105ddc, 24)
extern "C" u32 func_00105ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e39e0u + 0x1c8u)));
    if (t0 != a0) { *reinterpret_cast<u32*>((0x4e39e0u + 0x1ccu)) = static_cast<u32>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00105df4, 56)
extern "C" u32 __h18_lift_00105df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00105df4");
extern "C" u32 __h18_lift_00105df4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x1u);
    s[0] = r1;
    s[1] = 0x426f52f2u;
    s[2] = 0x49742400u;
    r1 = 0x4e39e0u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x1c4u), s[1]);
    _cfg_wr32((r1 + 0x1c0u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00105e2c, 16)
extern "C" void func_00105e2c(u32 val) {
    *reinterpret_cast<u8*>(0x465170u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00105e3c, 96)
extern "C" u32 __h18_lift_00105e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00105e3c");
extern "C" u32 __h18_lift_00105e3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4e39e0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = (r2) + (0x0u);
    r3 = _cfg_rd32((r3 + 0xc0u));
    if (Z) { goto L_00105e7c; }
    r12 = (r2) + (0x0u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = _cfg_rd32((r12 + 0x138u));
    if (Z) { goto L_00105e88; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00105e84; }
    (void)_cfg_sub_f(r3, 0x500u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r2 + 0x200u), r1); }
    (void)_cfg_sub_f(r12, 0x500u, N, Z, C, V);
    if (Z) { goto L_00105e84; }
    goto L_00105e90;
L_00105e7c:;
    (void)_cfg_sub_f(r3, 0x500u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r2 + 0x200u), r1); }
L_00105e84:;
    return r0;
L_00105e88:;
    (void)_cfg_sub_f(r12, 0x500u, N, Z, C, V);
    if (Z) { goto L_00105e84; }
L_00105e90:;
    _cfg_wr8((r2 + 0x201u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00106130, 48)
extern "C" u32 ui_func_00106130(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c5218(a0, a1, a2, a3);
    if (t0 != 0x0u) {
        u32 t1 = ui_func_002c5218(t0, 0u, 0u, 0u);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
        u32 t3 = ui_func_002c5188(t2, t1, 0u, 0u);
    }
    return 0x0u;
}

// DECOMP_FUNC(0x00106160, 48)
extern "C" u32 ui_func_00106160(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c5218(a0, a1, a2, a3);
    if (t0 != 0x0u) {
        u32 t1 = ui_func_002c5218(t0, 0u, 0u, 0u);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
        u32 t3 = ui_func_002c5188(t2, t1, 0u, 0u);
    }
    return 0x0u;
}

// DECOMP_FUNC(0x00106ce4, 116)
extern "C" u32 __h18_lift_00106ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00106ce4");
extern "C" u32 __h18_lift_00106ce4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e598u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00106d48; }
    r0 = __h18_call_0010f5b8(r0, r1, r2, r3);
    r0 = __h18_call_002c5fbc(r0, r1, r2, r3);
    r0 = __h18_call_0010f564(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00106d34; }
    r1 = 0x407f6bu;
    r0 = 0x4719e8u;
    r0 = __h18_call_0010fdc0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00106d2c; }
    r0 = __h18_call_0010fe28(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
L_00106d2c:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
L_00106d34:;
    r1 = 0x106d3cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = 0x1u;
    _cfg_wr8(r4, r0);
L_00106d48:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00106d78, 16)
extern "C" void func_00106d78(u32 val) {
    *reinterpret_cast<u8*>(0x44e7a8u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00106d88, 44)
extern "C" u32 func_00106d88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x44e7bcu));
    if (t0 != 0x0u) return t0;
    u32 t1 = func_0010fb34(t0, a1, a2, a3);
    u32 t2 = engine_func_00128098(t1, 0u, 0u, 0u);
    *reinterpret_cast<u8*>(0x44e7bcu) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x00106db4, 80)
extern "C" u32 __h18_lift_00106db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00106db4");
extern "C" u32 __h18_lift_00106db4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4091bcu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x471b64u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00106df4; }
    r0 = r4;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x471b64u;
    r3 = 0x0u;
    r1 = r4;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00106df8; }
L_00106df4:;
    r0 = 0x0u;
L_00106df8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00107020, 48)
extern "C" u32 __h18_lift_00107020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00107020");
extern "C" u32 __h18_lift_00107020(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x433158u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00107048; }
    r0 = 0x450u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00110d88(r0, r1, r2, r3); }
    _cfg_wr32(r4, r0);
L_00107048:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00107144, 112)
extern "C" u32 __h18_lift_00107144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00107144");
extern "C" u32 __h18_lift_00107144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0xd68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00111090(r0, r1, r2, r3); }
    r1 = 0x432fc8u;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c74"); // 0x002c0c74
// DECOMP_FUNC(0x001071b4, 84)
extern "C" u32 __h18_lift_001071b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001071b4");
extern "C" u32 __h18_lift_001071b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x3u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00107204; }
L_001071e4:;
    r0 = (r6) + ((r4 << 1u));
    r2 = 0x0u;
    r1 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd8(r0);
    r0 = __h18_call_002c0c74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001071e4; }
L_00107204:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
// DECOMP_FUNC(0x001074dc, 96)
extern "C" u32 __h18_lift_001074dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001074dc");
extern "C" u32 __h18_lift_001074dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = (r0) + (0x1ec00u);
    r2 = _cfg_rd16((r1 + 0x52u));
    r2 = (r2) + (r4);
    r2 = ((r2) & 0xFFFFu);
    (void)_cfg_sub_f(r2, 0x384u, N, Z, C, V);
    if (!C) { r0 = 0x0u; }
    _cfg_wr16((r1 + 0x52u), r2);
    if (!C) { goto L_00107538; }
    r0 = (r0) + (0x1ec00u);
    r2 = (r2) - (0x384u);
    r0 = (r0) + (0x51u);
    _cfg_wr16((r1 + 0x52u), r2);
    r1 = _cfg_rd8(r0);
    r1 = (r1) + (0x1u);
    r1 = (r1) & (0xffu);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    if (C) { r1 = (r1) - (0x18u); }
    if (C) { _cfg_wr8(r0, r1); }
    r0 = 0x1u;
L_00107538:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x001076a0, 56)
extern "C" u32 __h18_lift_001076a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001076a0");
extern "C" u32 __h18_lift_001076a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1ff81000u;
    r1 = _cfg_rd8((r0 + 0x84u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001076c8; }
    s[0] = _cfg_rd32((r0 + 0x80u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { r0 = 0x1u; }
    if (C && !Z) { goto L_001076cc; }
L_001076c8:;
    r0 = 0x0u;
L_001076cc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00107890, 72)
extern "C" u32 ui_func_00107890(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = ui_func_002c0a6c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t4 = ui_func_002c0a6c(t3, 0u, 0u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xf20u)));
    u32 t6 = ui_func_002c0a6c(t5, 0u, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xf24u)));
    u32 t8 = ui_func_002c0a6c(t7, 0u, 0u, 0u);
    u32 t9 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43e278u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00108018, 76)
extern "C" u32 __h18_lift_00108018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00108018");
extern "C" u32 __h18_lift_00108018(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00108034; }
    r0 = __h18_call_0011913c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108048; }
    goto L_0010805c;
L_00108034:;
    /* nop */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0010805c;
L_00108048:;
    r0 = r4;
    r0 = __h18_call_00118e3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_002c0110(r0, r1, r2, r3); }
L_0010805c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108064, 108)
extern "C" u32 __h18_lift_00108064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00108064");
extern "C" u32 __h18_lift_00108064(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd8((r0 + 0xe8cu));
    r1 = (r0) + (0xe00u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8((r1 + 0x8du)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001080c8; }
    r1 = _cfg_rd8((r1 + 0x95u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0xfdcu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001080c8; }
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0xd8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001080c8; }
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_001080c0; }
    r0 = __h18_call_001191e8(r0, r1, r2, r3);
    goto L_001080c8;
L_001080c0:;
    /* nop */
    r0 = __h18_call_00117970(r0, r1, r2, r3);
L_001080c8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108154, 108)
extern "C" u32 __h18_lift_00108154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00108154");
extern "C" u32 __h18_lift_00108154(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd8((r0 + 0xedcu));
    r1 = (r0) + (0xe00u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8((r1 + 0xddu)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00108194; }
    r1 = _cfg_rd8((r1 + 0xe5u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0xfdcu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00108194; }
    r0 = _cfg_rd8((r0 + 0xfd8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010819c; }
L_00108194:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0010819c:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_00117ca4(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108244, 16)
extern "C" void func_00108244(u32 val) {
    *reinterpret_cast<u8*>(0x44e098u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00108254, 96)
extern "C" u32 __h18_lift_00108254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00108254");
extern "C" u32 __h18_lift_00108254(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x465120u;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108290; }
    r0 = 0x9u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108290; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x8800000u, N, Z, C, V);
    if (Z) { r1 = 0x14000000u; }
    if (!Z) { r1 = 0x8800000u; }
    _cfg_wr32((r0 + 0x24u), r1);
L_00108290:;
    r2 = 0x116868u;
    r1 = 0x118b64u;
    r0 = 0x0u;
    r0 = __h18_call_00115bd0(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001082b4, 76)
extern "C" u32 __h18_lift_001082b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001082b4");
extern "C" u32 __h18_lift_001082b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    r5 = r0;
    if (Z) { r5 = (r0) | (0x4u); }
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r3 = r5;
    s[1] = s[0];
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108ab0, 96)
extern "C" u32 __h18_lift_00108ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00108ab0");
extern "C" u32 __h18_lift_00108ab0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108af8; }
    r0 = _cfg_rd8((r0 + 0x2bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108afc; }
    r0 = 0x0u;
    r0 = __h18_call_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00108af8; }
    r0 = _cfg_rd8((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_00113318(r0, r1, r2, r3); }
L_00108af8:;
    r0 = 0x0u;
L_00108afc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r1 = 0x44e0b0u;
    _cfg_wr8((r1 + 0x1u), r0);
    return __h18_call_0011a244(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001092b0, 60)
extern "C" u32 __h18_lift_001092b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001092b0");
extern "C" u32 __h18_lift_001092b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (~(0x0u));
    _cfg_wr32(sp, r0);
    r5 = r1;
    r0 = r4;
    r0 = __h18_call_002bf8d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001092e4; }
    r2 = 0x0u;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00118f6c(r0, r1, r2, r3);
L_001092e4:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001094c4, 96)
extern "C" u32 __h18_lift_001094c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001094c4");
extern "C" u32 __h18_lift_001094c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x9au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001094f8; }
    r0 = _cfg_rd8((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001094fc; }
    r0 = 0x0u;
    r0 = __h18_call_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00109500; }
L_001094f8:;
    r0 = 0x0u;
L_001094fc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00109500:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_00113208(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00109614, 16)
extern "C" void func_00109614(u32 val) {
    *reinterpret_cast<u8*>(0x4c5634u + 0x1e5u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00109ed8, 116)
extern "C" u32 __h18_lift_00109ed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00109ed8");
extern "C" u32 __h18_lift_00109ed8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x9au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00109f00; }
    r0 = _cfg_rd8((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00109f08; }
L_00109f00:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00109f08:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x200u;
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x0u;
    r0 = __h18_call_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xf9bu), r0);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xf9cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a0a8, 100)
extern "C" u32 __h18_lift_0010a0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010a0a8");
extern "C" u32 __h18_lift_0010a0a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x60u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a100; }
    r0 = _cfg_rd8((r0 + 0x63u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a104; }
    r0 = 0x0u;
    r0 = __h18_call_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010a100; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a100; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00113708(r0, r1, r2, r3);
L_0010a100:;
    r0 = 0x0u;
L_0010a104:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a10c, 48)
extern "C" u32 __h18_lift_0010a10c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_0010a10c");
extern "C" u32 __h18_lift_0010a10c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r12 = 0x465120u;
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r12 + 0x1cu), r0);
    _cfg_wr32((r12 + 0x20u), r2);
    _cfg_wr32((r12 + 0x2cu), r1);
    _cfg_wr32((r12 + 0x30u), r3);
    _cfg_wr32((r12 + 0x24u), s[0]);
    _cfg_wr32((r12 + 0x34u), s[1]);
    _cfg_wr32((r12 + 0x28u), s[2]);
    _cfg_wr32((r12 + 0x38u), s[3]);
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

// DECOMP_FUNC(0x0010a13c, 20)
extern "C" u32 __h18_lift_0010a13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010a13c");
extern "C" u32 __h18_lift_0010a13c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4e3f64u;
    r12 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r12);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a4a8, 28)
extern "C" u32 ui_func_0010a4a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((0x465120u + 0x10u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0010a4c4, 24)
extern "C" u32 func_0010a4c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x465058u));
    u32 t1 = (0x1u - t0);
    *reinterpret_cast<u32*>(0x465058u) = static_cast<u32>(t1);
    return 0x465058u;
}

// DECOMP_FUNC(0x0010ba24, 88)
extern "C" u32 __h18_lift_0010ba24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010ba24");
extern "C" u32 __h18_lift_0010ba24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x4daee8u;
    r3 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_0010ba30:;
    r4 = _cfg_rd32((r12 + (r3 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010ba50; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0010ba30; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0010ba50:;
    r4 = 0x4def18u;
    _cfg_wr32((r12 + (r3 << 2u)), r2);
    r4 = (r4) + ((r3 << 1u));
    _cfg_wr16(r4, r0);
    r0 = 0x4def28u;
    _cfg_wr32((r0 + (r3 << 2u)), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010be60, 32)
extern "C" u32 ui_func_0010be60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464a70u + 0x4u)));
    if (a0 < t0) { *reinterpret_cast<u32*>((0x464a70u + 0x8u)) = static_cast<u32>(a0); }
    u32 t1 = (a0 >= t0) ? (0x0u) : (a0);
    u32 t2 = (a0 < t0) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0010be80, 72)
extern "C" u32 __h18_lift_0010be80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010be80");
extern "C" u32 __h18_lift_0010be80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4e3cf4u;
    r3 = (r0 >> 20u);
    r12 = _cfg_rd32(r2);
    r2 = (r0 << 12u);
    r0 = _cfg_rd32((r12 + (r3 << 3u)));
    r2 = (r2 >> 12u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010beb8; }
L_0010bea0:;
    r3 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { goto L_0010bebc; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010bea0; }
L_0010beb8:;
    r0 = 0x0u;
L_0010bebc:;
    _cfg_wr32((r0 + 0x64u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010bec8, 52)
extern "C" u32 __h18_lift_0010bec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010bec8");
extern "C" u32 __h18_lift_0010bec8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4e1f68u;
    r0 = r4;
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010bef4; }
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00132f74(r0, r1, r2, r3);
L_0010bef4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010d180, 40)
extern "C" u32 __h18_lift_0010d180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0010d180");
extern "C" u32 __h18_lift_0010d180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x465064u;
    r2 = 0x0u;
    r3 = (r1) - (0xcu);
    _cfg_wr32(r3, r2);
    r2 = _cfg_rd32(r0);
    _cfg_wr32(r1, r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r1 + 0x4u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010d1a8, 124)
extern "C" u32 __h18_lift_0010d1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010d1a8");
extern "C" u32 __h18_lift_0010d1a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4e3cf4u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r4) + (0x0u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd8s((r1 + 0x10u));
    if (Z) { goto L_0010d1ec; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010d21c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d1e4; }
    r1 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x60u)); }
    if (Z) { r0 = __h18_call_002c50d0(r0, r1, r2, r3); }
L_0010d1e4:;
    r0 = 0x1u;
    goto L_0010d218;
L_0010d1ec:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0010d21c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d214; }
    r1 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010d214; }
    r0 = _cfg_rd32((r0 + 0x60u));
    r1 = 0x0u;
    r0 = __h18_call_002c52f0(r0, r1, r2, r3);
L_0010d214:;
    r0 = 0x0u;
L_0010d218:;
    _cfg_wr8((r4 + 0x10u), r0);
L_0010d21c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010d234, 24)
extern "C" u32 func_0010d234(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4e3154u + 0x15u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((0x4e3154u + 0x17u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0010d610, 28)
extern "C" u32 __h18_lift_0010d610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010d610");
extern "C" u32 __h18_lift_0010d610(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x464d90u;
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010db6c, 84)
extern "C" u32 engine_func_0010db6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0010fbe8(a0, a1, a2, a3);
    u32 t1 = engine_func_0010a1d4(t0, 0u, 0u, 0u);
    u32 t2 = ComWin_SetState(t1, 0u, 0u, 0u);
    u32 t3 = engine_func_002c4b30(0x4eaae0u, 0x70u, 0u, 0u);
    *reinterpret_cast<u16*>(0x4eaae0u) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((0x4eaae0u + 0x2u)) = static_cast<u16>(0x40u);
    *reinterpret_cast<u8*>((0x4eaae0u + 0x4u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u32*>((0x4eaae0u + 0x8u)) = static_cast<u32>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x0010dcc8, 92)
extern "C" u32 __h18_lift_0010dcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010dcc8");
extern "C" u32 __h18_lift_0010dcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010dd1c; }
    s[2] = 0x0u;
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_0010dd1c; }
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010dd1c; }
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_0010dd1c; }
    r1 = s[1];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010dd1c; }
    _cfg_wr32((r0 + 0x3cu), s[1]);
    _cfg_wr32((r0 + 0x40u), s[0]);
    r2 = _cfg_rd32((r0 + 0x38u));
    r1 = (r0) + (0x3cu);
    r0 = r2;
    return __h18_call_001537c4(r0, r1, r2, r3);
L_0010dd1c:;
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

// DECOMP_FUNC(0x0010dd24, 76)
extern "C" u32 __h18_lift_0010dd24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010dd24");
extern "C" u32 __h18_lift_0010dd24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x4e3154u;
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x1ecu), r1);
    __sync_synchronize();
    r3 = 0x1197c4u;
    r2 = 0x1u;
    r1 = 0x14u;
    _cfg_wr32((r0 + 0x1e8u), r3);
    r0 = 0x44e90cu;
    _cfg_wr32(r0, r1);
    _cfg_wr8((r4 + 0x15u), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010e550, 16)
extern "C" u32 func_0010e550() {
    return *reinterpret_cast<const u32*>(0x4651e8u + 0x8u);
}

// DECOMP_FUNC(0x0010e560, 16)
extern "C" u32 __h18_lift_0010e560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010e560");
extern "C" u32 __h18_lift_0010e560(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x465108u;
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010e570, 16)
extern "C" void ui_func_0010e570(u32 val) {
    *reinterpret_cast<u32*>(0x464d48u + 0x10u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0010e580, 60)
extern "C" u32 __h18_lift_0010e580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010e580");
extern "C" u32 __h18_lift_0010e580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e1f68u;
    r0 = (r1) + (0x400u);
    r1 = (r1) + (0x1000u);
    r1 = (r1) + (0x184u);
    r0 = (r0) + (0x384u);
    r1 = _cfg_rd8((r1 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010e5b4; }
    r1 = (r0) + (0x800u);
    r0 = (r0) + (0x800u);
    _cfg_wr32((r1 + 0x234u), s[0]);
    r0 = (r0) + (0x17cu);
    return __h18_call_00120f48(r0, r1, r2, r3);
L_0010e5b4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010e5bc, 16)
extern "C" void ui_func_0010e5bc(u32 val) {
    *reinterpret_cast<u32*>(0x464d48u + 0x28u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0010e5cc, 20)
extern "C" u32 ui_func_0010e5cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 & ~(0xffu));
    *reinterpret_cast<u32*>((0x464d48u + 0x8u)) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x0010e5e0, 16)
extern "C" void battle_func_0010e5e0(u32 val) {
    *reinterpret_cast<u32*>(0x465058u + 0x4u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0010e8c4, 96)
extern "C" u32 __h18_lift_0010e8c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010e8c4");
extern "C" u32 __h18_lift_0010e8c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e1f68u;
    r0 = (r1) + (0x400u);
    r1 = (r1) + (0x1000u);
    r1 = (r1) + (0x184u);
    r0 = (r0) + (0x384u);
    r1 = _cfg_rd8((r1 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010e8f8; }
    r1 = (r0) + (0x800u);
    r0 = (r0) + (0x800u);
    _cfg_wr32((r1 + 0x238u), s[0]);
    r0 = (r0) + (0x17cu);
    return __h18_call_00120f40(r0, r1, r2, r3);
L_0010e8f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010e9cc, 32)
extern "C" u32 engine_func_0010e9cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea58u + 0x4u)));
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>((0x44ea58u + 0x4u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0010ec3c, 16)
extern "C" u32 func_0010ec3c() {
    return *reinterpret_cast<const u32*>(0x4e39e0u + 0x1c0u);
}

// DECOMP_FUNC(0x0010ec4c, 32)
extern "C" void ui_func_0010ec4c(u32 val) {
    *reinterpret_cast<u32*>(0x464d48u + 0x24u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0010ed98, 60)
extern "C" u32 __h18_lift_0010ed98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ed98");
extern "C" u32 __h18_lift_0010ed98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e1f68u;
    r0 = (r1) + (0x400u);
    r1 = (r1) + (0x1000u);
    r1 = (r1) + (0x184u);
    r0 = (r0) + (0x384u);
    r1 = _cfg_rd8((r1 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010edcc; }
    r1 = (r0) + (0x800u);
    r0 = (r0) + (0x800u);
    _cfg_wr32((r1 + 0x23cu), s[0]);
    r0 = (r0) + (0x17cu);
    return __h18_call_00120f38(r0, r1, r2, r3);
L_0010edcc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f110, 16)
extern "C" u32 func_0010f110() {
    return *reinterpret_cast<const u8*>(0x44e0b0u);
}

// DECOMP_FUNC(0x0010f4e8, 60)
extern "C" u32 __h18_lift_0010f4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f4e8");
extern "C" u32 __h18_lift_0010f4e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4c6410u;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = 0x465600u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (Z) { r5 = 0x0u; }
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
