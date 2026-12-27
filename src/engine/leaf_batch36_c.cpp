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

extern "C" u32 __h18_call_002197b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002197b8"); // 0x002197b8


extern "C" u32 __h18_call_002c01b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c01b8"); // 0x002c01b8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c45c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c45c0"); // 0x002c45c0
extern "C" u32 __h18_call_002c5190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c5190"); // 0x002c5190
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002fdf00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectSave_func_002fdf00"); // 0x002fdf00
extern "C" u32 __h18_call_00309e64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00309e64"); // 0x00309e64
extern "C" u32 __h18_call_0030a824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030a824"); // 0x0030a824
extern "C" u32 __h18_call_0031bac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031bac8"); // 0x0031bac8
extern "C" u32 __h18_call_0031bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectSave_func_0031bc38"); // 0x0031bc38
extern "C" u32 __h18_call_00338e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00338e10"); // 0x00338e10
extern "C" u32 __h18_call_0033d638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033d638"); // 0x0033d638
extern "C" u32 __h18_call_003418fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003418fc"); // 0x003418fc
extern "C" u32 __h18_call_0034eda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034eda4"); // 0x0034eda4
extern "C" u32 __h18_call_0034ee28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034ee28"); // 0x0034ee28
extern "C" u32 __h18_call_0034fba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034fba4"); // 0x0034fba4
extern "C" u32 __h18_call_0034fbe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034fbe0"); // 0x0034fbe0
extern "C" u32 __h18_call_003570a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003570a4"); // 0x003570a4
extern "C" u32 __h18_call_00363a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363a90"); // 0x00363a90
extern "C" u32 __h18_call_003715e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003715e4"); // 0x003715e4
extern "C" u32 __h18_call_0037f770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f770"); // 0x0037f770
extern "C" u32 __h18_call_003883c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003883c8"); // 0x003883c8
extern "C" u32 __h18_call_003986c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003986c8"); // 0x003986c8
extern "C" u32 __h18_call_00398cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00398cc4"); // 0x00398cc4
extern "C" u32 __h18_call_003c1d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c1d48"); // 0x003c1d48
extern "C" u32 __h18_call_003c2540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c2540"); // 0x003c2540
extern "C" u32 __h18_call_003c3218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c3218"); // 0x003c3218
extern "C" u32 __h18_call_003c3468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c3468"); // 0x003c3468
extern "C" u32 __h18_call_003d6654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6654"); // 0x003d6654
extern "C" u32 __h18_call_003fb4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb4f4"); // 0x003fb4f4



extern "C" u32 __h18_call_002421b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002421b0"); // 0x002421b0
extern "C" u32 __h18_call_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdbcc"); // 0x002bdbcc
extern "C" u32 __h18_call_0030c030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030c030"); // 0x0030c030
extern "C" u32 __h18_call_00318de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00318de8"); // 0x00318de8
extern "C" u32 __h18_call_00360574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00360574"); // 0x00360574


extern "C" u32 camp_func_002976ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002976ac
extern "C" u32 camp_func_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029cee4
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002bb804(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb804
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e3c
extern "C" u32 func_00124158(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00124158
extern "C" u32 func_0022cd3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022cd3c
extern "C" u32 func_0023a354(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a354
extern "C" u32 func_0029cedc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029cedc
extern "C" u32 func_002c01b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c01b8
extern "C" u32 func_003524a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003524a0
extern "C" u32 func_0036a2a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a2a0
extern "C" u32 func_003ab5fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003ab5fc
extern "C" u32 func_003e4774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e4774
extern "C" u32 func_003e888c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e888c
extern "C" u32 func_003e896c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e896c
extern "C" u32 script_vm_func_0023ebc8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023ebc8
extern "C" u32 script_vm_func_002a497c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a497c
extern "C" u32 script_vm_func_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b49d8
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 ui_func_002a7540(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7540


// Batch 36 C: exact raw byte encodings in ARM mode; semantics are not reconstructed.

// Tail veneer at 0x00147830: reloads the global word at 0x0040B5AC, asks
// 0x002AD4F0 for the process/thread request base (returns 0x00471A84), then
// tail-branches to 0x00147C0C with (request_base, *0x0040B5AC, address, size).
// 0x00147C0C stores the pair in the CP15 TLS block and issues SVC 0x32; the
// kernel service behind that SVC is not recovered here.
extern "C" s32 func_00147830(void* address, u32 size);

// DECOMP_FUNC(0x002c25f0, 4)
extern "C" s32 engine_func_002c25f0(void* address, u32 size) {
    return func_00147830(address, size);
}

// DECOMP_FUNC(0x002c3b44, 4)
extern "C" u32 __h18_lift_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44");
extern "C" u32 __h18_lift_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002c3b48(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002d137c, 4)
extern "C" u32 func_002d137c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002e4234, 4)
extern "C" u32 func_002e4234(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0029cedc(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002f8170, 4)
extern "C" u32 func_002f8170(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00302454, 4)
extern "C" u32 func_00302454(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00340a04, 4)
extern "C" u32 func_00340a04(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003428a0, 4)
extern "C" u32 func_003428a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003434cc, 4)
extern "C" u32 func_003434cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00348ae0, 4)
extern "C" u32 func_00348ae0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0034a4e0, 4)
extern "C" u32 func_0034a4e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0034dda0, 4)
extern "C" u32 func_0034dda0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003522e8, 4)
extern "C" u32 func_003522e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003524a0(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00354d4c, 4)
extern "C" u32 script_vm_func_00354d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0023a354(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003570a0, 4)
extern "C" u32 __h18_lift_003570a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003570a0");
extern "C" u32 __h18_lift_003570a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_003570a4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00363a8c, 4)
extern "C" u32 __h18_lift_00363a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363a8c");
extern "C" u32 __h18_lift_00363a8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_00363a90(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0036ce40, 4)
extern "C" u32 func_0036ce40(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0036a2a0(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0036d8b4, 4)
extern "C" u32 func_0036d8b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0036a2a0(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0037f76c, 4)
extern "C" u32 __h18_lift_0037f76c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f76c");
extern "C" u32 __h18_lift_0037f76c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_0037f770(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0038aee0, 4)
extern "C" u32 func_0038aee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038bfa4, 4)
extern "C" u32 func_0038bfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038c0f8, 4)
extern "C" u32 func_0038c0f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038c438, 4)
extern "C" u32 func_0038c438(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038d598, 4)
extern "C" u32 func_0038d598(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00394938, 4)
extern "C" u32 func_00394938(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002bf9e8(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00394968, 4)
extern "C" u32 func_00394968(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00124158(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00395824, 4)
extern "C" u32 func_00395824(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00395a48, 4)
extern "C" u32 func_00395a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00396084, 4)
extern "C" u32 func_00396084(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003a8528, 4)
extern "C" u32 func_003a8528(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022cd3c(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003a852c, 4)
extern "C" u32 func_003a852c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022cd3c(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003a8530, 4)
extern "C" u32 func_003a8530(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022cd3c(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003abfa4, 4)
extern "C" u32 func_003abfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003ab5fc(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002c01b0, 8)
extern "C" u32 __h18_lift_002c01b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c01b0");
extern "C" u32 __h18_lift_002c01b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r0 = r0;
    return __h18_call_002c01b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c32f0, 8)
extern "C" u32 engine_func_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c5e3c(a0, a1, a2, 0x4u);
}

// DECOMP_FUNC(0x002c423c, 8)
extern "C" u32 __h18_lift_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c");
extern "C" u32 __h18_lift_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
    r0 = r0;
    return __h18_call_002c4244(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c45b8, 8)
extern "C" u32 __h18_lift_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8");
extern "C" u32 __h18_lift_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002c45c0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c5188, 8)
extern "C" u32 __h18_lift_002c5188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5188");
extern "C" u32 __h18_lift_002c5188(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002c5190(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c5834, 8)
extern "C" u32 __h18_lift_002c5834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5834");
extern "C" u32 __h18_lift_002c5834(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    r0 = r0;
    return __h18_call_002c583c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002cf06c, 8)
extern "C" u32 func_002cf06c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002b49d8(0x13u, a1, a2, a3);
}

// DECOMP_FUNC(0x002d65ac, 8)
extern "C" u32 func_002d65ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0xeu, a1, a2, a3);
}

// DECOMP_FUNC(0x002e2f3c, 8)
extern "C" u32 __h18_lift_002e2f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e2f3c");
extern "C" u32 __h18_lift_002e2f3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (C && !Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x002f1430, 8)
extern "C" u32 func_002f1430(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_0029cee4(0x1u, a1, a2, a3);
}

// DECOMP_FUNC(0x002f3468, 8)
extern "C" u32 __h18_lift_002f3468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f3468");
extern "C" u32 __h18_lift_002f3468(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x30u));
    return __h18_call_0030c030(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002fb0d8, 8)
extern "C" u32 __h18_lift_002fb0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002fb0d8");
extern "C" u32 __h18_lift_002fb0d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xf0u, N, Z, C, V);
    if (N != V) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x002fdef8, 8)
extern "C" u32 __h18_lift_002fdef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002fdef8");
extern "C" u32 __h18_lift_002fdef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (!Z && (N == V)) { return r0; }
    return __h18_call_002fdf00(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0030266c, 8)
extern "C" u32 __h18_lift_0030266c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030266c");
extern "C" u32 __h18_lift_0030266c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x9cu));
    return __h18_call_0030c030(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00305ad0, 8)
extern "C" u32 __h18_lift_00305ad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00305ad0");
extern "C" u32 __h18_lift_00305ad0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x30u));
    return __h18_call_00318de8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00309e5c, 8)
extern "C" u32 __h18_lift_00309e5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00309e5c");
extern "C" u32 __h18_lift_00309e5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00309e64(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00313aa4, 8)
extern "C" u32 __h18_lift_00313aa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00313aa4");
extern "C" u32 __h18_lift_00313aa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x9cu));
    return __h18_call_00318de8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0031bac0, 8)
extern "C" u32 __h18_lift_0031bac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031bac0");
extern "C" u32 __h18_lift_0031bac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0031bac8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0031bc30, 8)
extern "C" u32 __h18_lift_0031bc30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0031bc30");
extern "C" u32 __h18_lift_0031bc30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x40u, N, Z, C, V);
    if (!Z && (N == V)) { return r0; }
    return __h18_call_0031bc38(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00338e08, 8)
extern "C" u32 __h18_lift_00338e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00338e08");
extern "C" u32 __h18_lift_00338e08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_00338e10(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0033b6e0, 8)
extern "C" u32 __h18_lift_0033b6e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033b6e0");
extern "C" u32 __h18_lift_0033b6e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (N == V) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x003418f4, 8)
extern "C" u32 __h18_lift_003418f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003418f4");
extern "C" u32 __h18_lift_003418f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_003418fc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00343ce4, 8)
extern "C" u32 __h18_lift_00343ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00343ce4");
extern "C" u32 __h18_lift_00343ce4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00343d40, 8)
extern "C" u32 __h18_lift_00343d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00343d40");
extern "C" u32 __h18_lift_00343d40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00343d94, 8)
extern "C" u32 __h18_lift_00343d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343d94");
extern "C" u32 __h18_lift_00343d94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00346d30, 8)
extern "C" u32 func_00346d30(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a1, a1, a2, a3);
}

// DECOMP_FUNC(0x00348a14, 8)
extern "C" u32 func_00348a14(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a1, a1, a2, a3);
}

// DECOMP_FUNC(0x0034b3d4, 8)
extern "C" u32 func_0034b3d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a1, a1, a2, a3);
}

// DECOMP_FUNC(0x0034ed9c, 8)
extern "C" u32 __h18_lift_0034ed9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ed9c");
extern "C" u32 __h18_lift_0034ed9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_0034eda4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0034ee20, 8)
extern "C" u32 __h18_lift_0034ee20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ee20");
extern "C" u32 __h18_lift_0034ee20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_0034ee28(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0034fb9c, 8)
extern "C" u32 __h18_lift_0034fb9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034fb9c");
extern "C" u32 __h18_lift_0034fb9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0034fba4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0034fbd8, 8)
extern "C" u32 __h18_lift_0034fbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034fbd8");
extern "C" u32 __h18_lift_0034fbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0034fbe0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00354f48, 8)
extern "C" u32 func_00354f48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002bb804((a0 + 0x4u), a1, a2, a3);
}

// DECOMP_FUNC(0x003715dc, 8)
extern "C" u32 __h18_lift_003715dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003715dc");
extern "C" u32 __h18_lift_003715dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003715e4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00379bcc, 8)
extern "C" u32 __h18_lift_00379bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379bcc");
extern "C" u32 __h18_lift_00379bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    return __h18_call_002bdbcc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00385cbc, 8)
extern "C" u32 script_vm_func_00385cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x27u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385cfc, 8)
extern "C" u32 script_vm_func_00385cfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x26u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385d04, 8)
extern "C" u32 script_vm_func_00385d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x28u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385d0c, 8)
extern "C" u32 func_00385d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_0023ebc8(0x26u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385d2c, 8)
extern "C" u32 func_00385d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_0023ebc8(0x28u, a1, a2, a3);
}

// DECOMP_FUNC(0x003883c0, 8)
extern "C" u32 __h18_lift_003883c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003883c0");
extern "C" u32 __h18_lift_003883c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003883c8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003951ec, 8)
extern "C" u32 shop_func_003951ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002b49d8(0xfu, a1, a2, a3);
}

// DECOMP_FUNC(0x003986c0, 8)
extern "C" u32 __h18_lift_003986c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003986c0");
extern "C" u32 __h18_lift_003986c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = r0;
    return __h18_call_003986c8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00398cbc, 8)
extern "C" u32 __h18_lift_00398cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00398cbc");
extern "C" u32 __h18_lift_00398cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00398cc4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003a0bb0, 8)
extern "C" u32 engine_func_003a0bb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_002a7540(0x0u, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbcc8, 8)
extern "C" u32 script_vm_func_003bbcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_0023ebc8(0x33u, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbd14, 8)
extern "C" u32 script_vm_func_003bbd14(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x33u, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbd1c, 8)
extern "C" u32 func_003bbd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x33u, a1, a2, a3);
}

// DECOMP_FUNC(0x003c1d40, 8)
extern "C" u32 __h18_lift_003c1d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c1d40");
extern "C" u32 __h18_lift_003c1d40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_003c1d48(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003c2538, 8)
extern "C" u32 __h18_lift_003c2538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c2538");
extern "C" u32 __h18_lift_003c2538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_003c2540(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003c3034, 8)
extern "C" u32 func_003c3034(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002c01b8(a0, a1, 0x1u, a3);
}

// DECOMP_FUNC(0x003c303c, 8)
extern "C" u32 func_003c303c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002c01b8(a0, a1, 0x3u, a3);
}

// DECOMP_FUNC(0x003c3210, 8)
extern "C" u32 __h18_lift_003c3210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3210");
extern "C" u32 __h18_lift_003c3210(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_003c3218(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003c3460, 8)
extern "C" u32 __h18_lift_003c3460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3460");
extern "C" u32 __h18_lift_003c3460(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003c3468(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003d664c, 8)
extern "C" u32 __h18_lift_003d664c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d664c");
extern "C" u32 __h18_lift_003d664c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_003d6654(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003e5184, 8)
extern "C" u32 func_003e5184(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003e4774(a0, a1, a2, 0x1u);
}

// DECOMP_FUNC(0x003e8b20, 8)
extern "C" u32 func_003e8b20(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003e896c(a0, a1, a2, 0x3u);
}

// DECOMP_FUNC(0x003e8b28, 8)
extern "C" u32 func_003e8b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003e888c(a0, a1, a2, 0x3u);
}

// DECOMP_FUNC(0x003fb4ec, 8)
extern "C" u32 __h18_lift_003fb4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb4ec");
extern "C" u32 __h18_lift_003fb4ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003fb4f4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002e8278, 12)
extern "C" u32 __h18_lift_002e8278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e8278");
extern "C" u32 __h18_lift_002e8278(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd32((r0 + 0x30u));
    return __h18_call_002197b8(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002f88f0, 12)
extern "C" u32 __h18_lift_002f88f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f88f0");
extern "C" u32 __h18_lift_002f88f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd32((r0 + 0x9cu));
    return __h18_call_002197b8(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0030a818, 12)
extern "C" u32 __h18_lift_0030a818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030a818");
extern "C" u32 __h18_lift_0030a818(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_0030a824(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003292a0, 12)
extern "C" u32 __h18_lift_003292a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003292a0");
extern "C" u32 __h18_lift_003292a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x14bu;
    return __h18_call_002421b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0032938c, 12)
extern "C" u32 __h18_lift_0032938c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032938c");
extern "C" u32 __h18_lift_0032938c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x10bu;
    return __h18_call_002421b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0033d62c, 12)
extern "C" u32 __h18_lift_0033d62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033d62c");
extern "C" u32 __h18_lift_0033d62c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0033d638(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0034232c, 12)
extern "C" u32 __h18_lift_0034232c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0034232c");
extern "C" u32 __h18_lift_0034232c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x6eu, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00351d54, 12)
extern "C" u32 __h18_lift_00351d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351d54");
extern "C" u32 __h18_lift_00351d54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471bacu;
    return __h18_call_00360574(r0, r1, r2, r3);
    return r0;
}
