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

extern "C" u32 __h18_call_001db4b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001db4b0"); // 0x001db4b0
extern "C" u32 __h18_call_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00237a94"); // 0x00237a94


extern "C" u32 __h18_call_002972e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002972e8"); // 0x002972e8
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002b8584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b8584"); // 0x002b8584
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c5918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c5918"); // 0x002c5918
extern "C" u32 __h18_call_002c5948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5948"); // 0x002c5948
extern "C" u32 __h18_call_002cc234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cc234"); // 0x002cc234
extern "C" u32 __h18_call_00379c08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379c08"); // 0x00379c08
extern "C" u32 __h18_call_003e0860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0860"); // 0x003e0860



extern "C" u32 __h18_call_001eb3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eb3f4"); // 0x001eb3f4
extern "C" u32 __h18_call_00243478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00243478"); // 0x00243478
extern "C" u32 __h18_call_00263e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263e60"); // 0x00263e60
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002be7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be7f4"); // 0x002be7f4
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0efc"); // 0x002c0efc
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_00345194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_MemoryArenaAllocate"); // 0x00345194
extern "C" u32 __h18_call_003945d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003945d8"); // 0x003945d8
extern "C" u32 __h18_call_0039bef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039bef8"); // 0x0039bef8
extern "C" u32 __h18_call_0039c280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c280"); // 0x0039c280
extern "C" u32 __h18_call_0039c4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039c4f0"); // 0x0039c4f0
extern "C" u32 __h18_call_003bbf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bbf14"); // 0x003bbf14
extern "C" u32 __h18_call_003bbfb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bbfb0"); // 0x003bbfb0


extern "C" u32 camp_func_00218ae4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00218ae4
extern "C" u32 effPolygonRing_func_002c7a54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c7a54
extern "C" u32 engine_func_0023e030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e030
extern "C" u32 engine_func_0024af9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024af9c
extern "C" u32 engine_func_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c60c
extern "C" u32 engine_func_002572dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002572dc
extern "C" u32 engine_func_00262b28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262b28
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_00358d78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00358d78
extern "C" u32 func_002e8140(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e8140
extern "C" u32 ui_func_00243100(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243100
extern "C" u32 ui_func_00243478(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243478


extern "C" u32 AsdTMTexTable_func_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4e28
extern "C" u32 EffectEditor_func_0024246c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024246c
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002af854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af854
extern "C" u32 camp_func_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a06dc
extern "C" u32 camp_func_002a6214(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6214
extern "C" u32 engine_func_00242364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00242364
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002c2430(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2430
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 func_001f4cf4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001f4cf4
extern "C" u32 func_0024bb18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bb18
extern "C" u32 func_002cffec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cffec
extern "C" u32 script_vm_func_0027e00c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e00c
extern "C" u32 script_vm_func_0027e094(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e094
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 ui_func_0024bb80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bb80
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 37 B: exact raw byte encodings in ARM mode; semantics are not reconstructed.

// DECOMP_FUNC(0x002f5020, 28)
extern "C" u32 __h18_lift_002f5020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5020");
extern "C" u32 __h18_lift_002f5020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0x464fa8u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    return __h18_call_003e0860(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0030ef94, 28)
extern "C" u32 func_0030ef94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003100c8, 28)
extern "C" u32 script_vm_func_003100c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002aeb2c(0x2fu, 0x0u, a2, a3);
    return engine_func_002aea7c(0x2fu, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00315500, 28)
extern "C" u32 func_00315500(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003156e4, 28)
extern "C" u32 func_003156e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    return engine_func_002c4360(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003158c4, 28)
extern "C" u32 func_003158c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    return engine_func_002c4360(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00316d10, 28)
extern "C" u32 engine_func_00316d10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = engine_func_0024af9c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00316e10, 28)
extern "C" u32 engine_func_00316e10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = engine_func_0024af9c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d328, 28)
extern "C" u32 func_0031d328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d4a4, 28)
extern "C" u32 func_0031d4a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d608, 28)
extern "C" u32 engine_func_0031d608(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = engine_func_0024af9c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031ebd8, 28)
extern "C" u32 func_0031ebd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb8u)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x0031fa94, 28)
extern "C" u32 func_0031fa94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003216f0, 28)
extern "C" u32 func_003216f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00321e38, 28)
extern "C" u32 func_00321e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb8u)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x8cu);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00321e88, 28)
extern "C" u32 func_00321e88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb8u)));
    u32 t2 = (0x44fdc0u + 0x38u);
    u32 t3 = (t0 + 0x8cu);
    return ui_func_00243478(t3, t1, t2, 0x44fdc0u);
}

// DECOMP_FUNC(0x00323be4, 28)
extern "C" u32 func_00323be4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x34u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x0032458c, 28)
extern "C" u32 func_0032458c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00324704, 28)
extern "C" u32 func_00324704(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00324b3c, 28)
extern "C" u32 func_00324b3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00324ba8, 28)
extern "C" u32 __h18_lift_00324ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00324ba8");
extern "C" u32 __h18_lift_00324ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = 0x44fd18u;
    r1 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0 + 0xb8u);
    r2 = (r3) + (0x70u);
    r0 = (r0) + (0x40u);
    return __h18_call_00243478(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00324bc4, 28)
extern "C" u32 __h18_lift_00324bc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00324bc4");
extern "C" u32 __h18_lift_00324bc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = 0x44fd18u;
    r1 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0 + 0xb8u);
    r2 = (r3) + (0x70u);
    r0 = (r0) + (0x6cu);
    return __h18_call_00243478(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00324be0, 28)
extern "C" u32 __h18_lift_00324be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00324be0");
extern "C" u32 __h18_lift_00324be0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = 0x44fd18u;
    r1 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0 + 0xb8u);
    r2 = (r3) + (0x70u);
    r0 = (r0) + (0x30u);
    return __h18_call_00243478(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00324bfc, 28)
extern "C" u32 __h18_lift_00324bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00324bfc");
extern "C" u32 __h18_lift_00324bfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = 0x44fd18u;
    r1 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0 + 0xb8u);
    r2 = (r3) + (0x70u);
    r0 = (r0) + (0x5cu);
    return __h18_call_00243478(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00327a34, 28)
extern "C" u32 func_00327a34(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x327a48u, 0x44ef20u, 0x3u, a3);
}

// DECOMP_FUNC(0x00328688, 28)
extern "C" u32 func_00328688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x0032898c, 28)
extern "C" u32 func_0032898c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x34u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x00328c40, 28)
extern "C" u32 func_00328c40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x34u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x00328ccc, 28)
extern "C" u32 func_00328ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x328cd8u, 0x10u, a2, a3);
}

// DECOMP_FUNC(0x00328ce8, 28)
extern "C" u32 func_00328ce8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00328d04, 28)
extern "C" u32 __h18_lift_00328d04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00328d04");
extern "C" u32 __h18_lift_00328d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = 0x44fd50u;
    r1 = _cfg_rd32((r0 + 0x8cu));
    r0 = (r0 + 0x8cu);
    r2 = (r3) + (0x38u);
    r0 = (r0) + (0x14u);
    return __h18_call_00243478(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00328d20, 28)
extern "C" u32 __h18_lift_00328d20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00328d20");
extern "C" u32 __h18_lift_00328d20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = 0x44fd50u;
    r1 = _cfg_rd32((r0 + 0x8cu));
    r0 = (r0 + 0x8cu);
    r2 = (r3) + (0x38u);
    r0 = (r0) + (0x40u);
    return __h18_call_00243478(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003292ac, 28)
extern "C" u32 func_003292ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3292b8u, 0x10u, a2, a3);
}

// DECOMP_FUNC(0x0034056c, 28)
extern "C" u32 __h18_lift_0034056c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0034056c");
extern "C" u32 __h18_lift_0034056c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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
    { u32 _b = sp;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r12 = (r0) + (0x40u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r12 = (r0) + (0x4cu);
    _cfg_wr32((r0 + 0x58u), s[0]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = r0;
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
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r1 = _cfg_rd32(_a); r0 = _wb; }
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

// DECOMP_FUNC(0x00360f48, 28)
extern "C" u32 __h18_lift_00360f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360f48");
extern "C" u32 __h18_lift_00360f48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[5] = 0x0u;
    _cfg_vcmp_f(s[1], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_vcmp_f(s[0], s[5], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { r0 = 0x0u; }
    if (Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003ade40, 28)
extern "C" u32 func_003ade40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_002cffec(t2, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x003ae4f0, 28)
extern "C" u32 func_003ae4f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a1));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t2 = (t1 + 0x2000u);
    u32 t3 = (t2 + 0x460u);
    return func_001f4cf4(t3, t0, a2, a3);
}

// DECOMP_FUNC(0x003bb980, 28)
extern "C" u32 engine_func_003bb980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdTMTexTable_func_002c4e28(0x2au, a1, a2, a3);
    return camp_func_002a6214(0x2au, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x003bbbd8, 28)
extern "C" u32 script_vm_func_003bbbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002aeb2c(0x2au, 0x0u, a2, a3);
    return engine_func_002aea7c(0x2au, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003ea530, 28)
extern "C" u32 camp_func_003ea530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x1u + (a1 << 0x1u));
    u32 t1 = Tbb_GetGlobalSubTable(0x26u, t0, a2, a3);
    return Tbb_GetRowCount(t1, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002c3ae0, 32)
extern "C" u32 __h18_lift_002c3ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3ae0");
extern "C" u32 __h18_lift_002c3ae0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32(r0, r1);
    _cfg_wr16((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0xeu), r1);
    r0 = (r0) + (0x10u);
    r0 = r0;
    return __h18_call_002c3b00(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c5624, 32)
extern "C" u32 __h18_lift_002c5624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5624");
extern "C" u32 __h18_lift_002c5624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x44e3b0u;
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    if (Z) { goto L_002c563c; }
    return __h18_call_002c0efc(r0, r1, r2, r3);
L_002c563c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e706c, 32)
extern "C" u32 __h18_lift_002e706c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e706c");
extern "C" u32 __h18_lift_002e706c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r3 = (r0) + (0x1cu);
    r2 = (r0) + (0x21u);
    r1 = (0x2e7080u) + (0x4u);
    r0 = r12;
    return __h18_call_002be7f4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e84f0, 32)
extern "C" u32 engine_func_002e84f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4474f0u + 0x4u)));
    *reinterpret_cast<u8*>((t0 + 0x2b0u)) = static_cast<u8>(0x1u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x2b4u)));
    return camp_func_002a06dc(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002eb144, 32)
extern "C" u32 __h18_lift_002eb144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eb144");
extern "C" u32 __h18_lift_002eb144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eb15c; }
    r0 = (r0) + (0x40u);
    return __h18_call_0039bef8(r0, r1, r2, r3);
L_002eb15c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f98c0, 32)
extern "C" u32 engine_func_002f98c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0024c60c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0xcu)));
    return effPolygonRing_func_002c7a54(t1, t0, t1, 0u);
}

// DECOMP_FUNC(0x002fb4a0, 32)
extern "C" u32 __h18_lift_002fb4a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002fb4a0");
extern "C" u32 __h18_lift_002fb4a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fb4b8; }
    r0 = (r0) + (0x40u);
    return __h18_call_0039c4f0(r0, r1, r2, r3);
L_002fb4b8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fecfc, 32)
extern "C" u32 ui_func_002fecfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    u32 t2 = engine_func_002c2430(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00315940, 32)
extern "C" u32 engine_func_00315940(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0024c60c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0xcu)));
    return func_002e8140(t1, t0, t1, 0u);
}

// DECOMP_FUNC(0x00323fd0, 32)
extern "C" u32 func_00323fd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x30u)));
    u32 t2 = (t0 + 0xf0u);
    return ui_func_00243100(t2, t1, 0x44fce0u, a3);
}

// DECOMP_FUNC(0x00323ff0, 32)
extern "C" u32 func_00323ff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x30u)));
    u32 t2 = (t0 + 0xe0u);
    return ui_func_00243100(t2, t1, 0x44fce0u, a3);
}

// DECOMP_FUNC(0x003271b0, 32)
extern "C" u32 func_003271b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x1cu);
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)));
    u32 t4 = (t1 + 0x60u);
    return ui_func_00243478(t4, t3, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00327af8, 32)
extern "C" u32 func_00327af8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x1cu);
    u32 t2 = (0x44fdc0u + 0x38u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)));
    u32 t4 = (t1 + 0x8cu);
    return ui_func_00243478(t4, t3, t2, 0x44fdc0u);
}

// DECOMP_FUNC(0x0032878c, 32)
extern "C" u32 func_0032878c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x44u);
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)));
    u32 t4 = (t1 + 0x60u);
    return ui_func_00243478(t4, t3, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x003287ac, 32)
extern "C" u32 func_003287ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x3287c0u, 0x44f000u, 0x2u, a3);
}

// DECOMP_FUNC(0x003287cc, 32)
extern "C" u32 func_003287cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x3287e0u, 0x44eb60u, 0x10u, a3);
}

// DECOMP_FUNC(0x00328910, 32)
extern "C" u32 func_00328910(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x32891cu, 0x20u, a2, a3);
}

// DECOMP_FUNC(0x0032896c, 32)
extern "C" u32 func_0032896c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x30u)));
    u32 t2 = (t0 + 0x98u);
    return ui_func_00243100(t2, t1, 0x44fce0u, a3);
}

// DECOMP_FUNC(0x00328e90, 32)
extern "C" u32 func_00328e90(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x328ea4u, 0x44ef80u, 0x2u, a3);
}

// DECOMP_FUNC(0x00328f20, 32)
extern "C" u32 func_00328f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x328f34u, 0x44f180u, 0x6u, a3);
}

// DECOMP_FUNC(0x00328f40, 32)
extern "C" u32 func_00328f40(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x328f54u, 0x44f2c0u, 0x8u, a3);
}

// DECOMP_FUNC(0x00329130, 32)
extern "C" u32 func_00329130(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329144u, 0x44f040u, 0xbu, a3);
}

// DECOMP_FUNC(0x00329150, 32)
extern "C" u32 func_00329150(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329164u, 0x44ed20u, 0x9u, a3);
}

// DECOMP_FUNC(0x003291b8, 32)
extern "C" u32 func_003291b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3291c4u, 0x20u, a2, a3);
}

// DECOMP_FUNC(0x003292ec, 32)
extern "C" u32 func_003292ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3292f8u, 0x4u, a2, a3);
}

// DECOMP_FUNC(0x0032936c, 32)
extern "C" u32 func_0032936c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329380u, 0x44efc0u, 0x2u, a3);
}

// DECOMP_FUNC(0x00339ff4, 32)
extern "C" u32 func_00339ff4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t1 = script_vm_func_0027e094(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    return script_vm_func_0027e00c(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0033f99c, 32)
extern "C" u32 engine_func_0033f99c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x100u);
    return engine_func_002c5ff4(t1, a0, 0x44u, 0u);
}

// DECOMP_FUNC(0x0035ec98, 32)
extern "C" u32 __h18_lift_0035ec98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ec98");
extern "C" u32 __h18_lift_0035ec98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r3 = 0x0u;
    _cfg_wr32(r2, r1);
    r2 = (r2 + 0x4u);
    r0 = (r1) + (0xc00u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = r1;
    r1 = 0xc00u;
    return __h18_call_002c3b48(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0038d790, 32)
extern "C" u32 __h18_lift_0038d790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d790");
extern "C" u32 __h18_lift_0038d790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421ec8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x18u);
    r0 = __h18_call_003945d8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x18u);
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ae4d0, 32)
extern "C" u32 func_003ae4d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x3ec0u);
    return battle_func_002af854(t2, 0xeu, 0x0u, a3);
}

// DECOMP_FUNC(0x003da180, 32)
extern "C" u32 engine_func_003da180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c4b30(a0, 0xc8u, a2, a3);
    u32 t1 = (a0 + 0xc8u);
    return engine_func_002c4b30(t1, 0xc8u, 0u, 0u);
}

// DECOMP_FUNC(0x002c5f58, 36)
extern "C" void* ui_func_002c5f58(void* base, void (*fn)(void*), u32 stride, u32 count) {
    if (fn != nullptr) {
        u8* p = static_cast<u8*>(base);
        while (count != 0u) {
            fn(p);
            p += stride;
            --count;
        }
    }
    return base;
}

// DECOMP_FUNC(0x002cbdc0, 36)
extern "C" u32 __h18_lift_002cbdc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbdc0");
extern "C" u32 __h18_lift_002cbdc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0; _cfg_logic_f(r1, N, Z);
    r0 = 0xe7e3ffffu;
    if (Z) { goto L_002cbdd8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    return r0;
L_002cbdd8:;
    /* nop */
    return __h18_call_001eb3f4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e1a88, 36)
extern "C" u32 __h18_lift_002e1a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e1a88");
extern "C" u32 __h18_lift_002e1a88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1aa4; }
    r0 = _cfg_rd32((r1 + 0x4u));
    return __h18_call_003bbfb0(r0, r1, r2, r3);
L_002e1aa4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f49a4, 36)
extern "C" u32 __h18_lift_002f49a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f49a4");
extern "C" u32 __h18_lift_002f49a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44cdf0u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f49c0; }
    r1 = r0;
    r0 = (r2) + (0x40u);
    return __h18_call_0039c280(r0, r1, r2, r3);
L_002f49c0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f7c64, 36)
extern "C" u32 ui_func_002f7c64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x248u)));
    u32 t3 = ui_func_0024bb80(t1, 0u, 0u, 0u);
    return func_0024bb18(t2, t3, 0u, 0u);
}

// DECOMP_FUNC(0x002fca44, 36)
extern "C" u32 __h18_lift_002fca44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002fca44");
extern "C" u32 __h18_lift_002fca44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fca60; }
    r0 = _cfg_rd32((r1 + 0x4u));
    return __h18_call_003bbf14(r0, r1, r2, r3);
L_002fca60:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00308c58, 36)
extern "C" u32 __h18_lift_00308c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00308c58");
extern "C" u32 __h18_lift_00308c58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4a1264u;
    r12 = ((r0 << 4u)) - (r0);
    r0 = (r12) + ((r0 << 5u));
    r0 = (r3) + ((r0 << 3u));
    _cfg_wr32((r0 + 0x134u), r1);
    r0 = (r0 + 0x134u);
    r0 = (r0) + (0x4u);
    r1 = r2;
    return __h18_call_002bf86c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00329170, 36)
extern "C" u32 func_00329170(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329184u, 0x44ee20u, 0x9u, a3);
}

// DECOMP_FUNC(0x00329194, 36)
extern "C" u32 func_00329194(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3291a4u, 0x143u, a2, a3);
}

// DECOMP_FUNC(0x00329258, 36)
extern "C" u32 func_00329258(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x32926cu, 0x44f3a0u, 0xbu, a3);
}

// DECOMP_FUNC(0x0032927c, 36)
extern "C" u32 func_0032927c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329290u, 0x44f230u, 0x5u, a3);
}

// DECOMP_FUNC(0x003292c8, 36)
extern "C" u32 func_003292c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3292d8u, 0x101u, a2, a3);
}

// DECOMP_FUNC(0x00329398, 36)
extern "C" u32 func_00329398(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3293a8u, 0x101u, a2, a3);
}

// DECOMP_FUNC(0x003293bc, 36)
extern "C" u32 func_003293bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3293ccu, 0x101u, a2, a3);
}

// DECOMP_FUNC(0x003293e0, 36)
extern "C" u32 func_003293e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3293f0u, 0x143u, a2, a3);
}

// DECOMP_FUNC(0x0033f8e8, 36)
extern "C" u32 func_0033f8e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420348u);
    u32 t0 = engine_func_0023e030(a0, 0x420348u, a2, a3);
    return engine_func_002b2520(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00379be4, 36)
extern "C" u32 __h18_lift_00379be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379be4");
extern "C" u32 __h18_lift_00379be4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r1 = (r1) + (0xecu);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_00379c08(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003a8a70, 36)
extern "C" u32 __h18_lift_003a8a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a8a70");
extern "C" u32 __h18_lift_003a8a70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4220ccu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x55cu);
    r0 = __h18_call_00263e60(r0, r1, r2, r3);
    r0 = (r0) - (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x15cu);
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003aaa6c, 36)
extern "C" u32 __h18_lift_003aaa6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aaa6c");
extern "C" u32 __h18_lift_003aaa6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4220ccu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x55cu);
    r0 = __h18_call_00263e60(r0, r1, r2, r3);
    r0 = (r0) - (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x15cu);
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ac664, 36)
extern "C" u32 __h18_lift_003ac664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ac664");
extern "C" u32 __h18_lift_003ac664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4220ccu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x55cu);
    r0 = __h18_call_00263e60(r0, r1, r2, r3);
    r0 = (r0) - (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x15cu);
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ad804, 36)
extern "C" u32 __h18_lift_003ad804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ad804");
extern "C" u32 __h18_lift_003ad804(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4220ccu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x55cu);
    r0 = __h18_call_00263e60(r0, r1, r2, r3);
    r0 = (r0) - (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x15cu);
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ae5ec, 36)
extern "C" u32 engine_func_003ae5ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    *reinterpret_cast<u32*>((0x7e38u + t0)) = static_cast<u32>(0x4u);
    u32 t1 = (t0 + 0x8u);
    return camp_func_00218ae4(t1, 0x7e38u, 0x4u, a3);
}

// DECOMP_FUNC(0x002c58f0, 40)
extern "C" u32 __h18_lift_002c58f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c58f0");
extern "C" u32 __h18_lift_002c58f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002b8584(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002972e8(r0, r1, r2, r3);
    r0 = 0x4u;
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x4u;
    r0 = r0;
    return __h18_call_002c5918(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002cc20c, 40)
extern "C" u32 __h18_lift_002cc20c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cc20c");
extern "C" u32 __h18_lift_002cc20c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    s[0] = _cfg_rd32(r2);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { return r0; }
    return __h18_call_002cc234(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002eb574, 40)
extern "C" u32 __h18_lift_002eb574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002eb574");
extern "C" u32 __h18_lift_002eb574(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eb594; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00345194(r0, r1, r2, r3);
L_002eb594:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356f80, 40)
extern "C" u32 func_00356f80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t2 = engine_func_00262b28(t1, a1, a2, a3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x0u);
    return engine_func_002b2520(a0, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x00358f0c, 40)
extern "C" u32 func_00358f0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420a9cu);
    u32 t0 = engine_func_00358d78(a0, a1, a2, a3);
    return engine_func_002b2520(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0037b698, 40)
extern "C" u32 engine_func_0037b698(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + 0x174u);
    u32 t1 = engine_func_002c3aa8(t0, a1, a2, a3);
    *reinterpret_cast<u32*>((a1 + 0x170u)) = static_cast<u32>(a0);
    return engine_func_002c3a24(t0, 0u, 0u, 0u);
}
