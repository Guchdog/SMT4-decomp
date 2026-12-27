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


// Literal words after each unconditional return stay at their original PC-relative offsets.
// DECOMP_FUNC(0x00259544, 24)
extern "C" u32 __h18_lift_00259544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00259544");
extern "C" u32 __h18_lift_00259544(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4937a0u;
    r3 = 0x1u;
    _cfg_wr8(r2, r3);
    { u32 _a = (r2 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00269f1c, 24)
extern "C" u32 camp_func_00269f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    if (t0 != 0x0u) { *reinterpret_cast<u32*>((t0 + 0xd34u)) = static_cast<u32>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0026ca0c, 24)
extern "C" u32 script_vm_func_0026ca0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x14u)) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0026dd50, 24)
extern "C" u32 script_vm_func_0026dd50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0x61u)));
    return t2;
}

// DECOMP_FUNC(0x00273a98, 24)
extern "C" u32 script_vm_func_00273a98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    *reinterpret_cast<u32*>((t0 + 0x30u)) = static_cast<u32>(0x2u);
    return t0;
}

// DECOMP_FUNC(0x00282e54, 24)
extern "C" u32 battle_func_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9800u);
    u32 t2 = (t1 + 0x74u);
    return t2;
}

// DECOMP_FUNC(0x00282f24, 24)
extern "C" u32 script_vm_func_00282f24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002891c8, 24)
extern "C" u32 ui_func_002891c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f800u);
    u32 t2 = (t1 + 0xe8u);
    return t2;
}

// DECOMP_FUNC(0x0028d838, 24)
extern "C" u32 __h18_lift_0028d838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d838");
extern "C" u32 __h18_lift_0028d838(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da28u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd8s((r0 + 0xcbu));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028df3c, 24)
extern "C" uint32_t ui_func_0028df3c(uint32_t value) {
    if (value + 1u < 3u) {
        *reinterpret_cast<volatile uint32_t*>(0x0043e0bcu) = value;
    }
    return value;
}

// DECOMP_FUNC(0x00291000, 24)
extern "C" u32 script_vm_func_00291000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x4c9u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00295780, 24)
extern "C" u32 script_vm_func_00295780(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434210u));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x2f4u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00299084, 24)
extern "C" u32 script_vm_func_00299084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 >= 0x15eu) ? (0x1u) : (a0);
    u32 t1 = (a0 < 0x15eu) ? (0x0u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0029a400, 24)
extern "C" u32 engine_func_0029a400(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    *reinterpret_cast<u8*>((t1 + 0x2eeu)) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029c6ac, 24)
extern "C" u32 camp_func_0029c6ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2e4u)));
    return t2;
}

// DECOMP_FUNC(0x0029e248, 24)
extern "C" u32 camp_func_0029e248(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0x60u)));
    return t2;
}

// DECOMP_FUNC(0x002a0f50, 24)
extern "C" u32 script_vm_func_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4cau)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002a0fac, 24)
extern "C" u32 camp_func_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0x18u);
    return t2;
}

// DECOMP_FUNC(0x002adf14, 24)
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0xb800u);
    u32 t2 = (t1 + 0x1a4u);
    return t2;
}

// DECOMP_FUNC(0x002af630, 24)
extern "C" u32 func_002af630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4652a0u));
    u32 t1 = (a0 + t0);
    *reinterpret_cast<u32*>(0x4652a0u) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x002b6e60, 24)
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9000u);
    u32 t2 = (t1 + 0x198u);
    return t2;
}

// DECOMP_FUNC(0x002b8ccc, 24)
extern "C" u32 camp_func_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4c9u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002b90a8, 24)
extern "C" u32 __h18_lift_002b90a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b90a8");
extern "C" u32 __h18_lift_002b90a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcb0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bbd40, 24)
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1e800u);
    u32 t2 = (t1 + 0x1acu);
    return t2;
}

// DECOMP_FUNC(0x002bf2b4, 24)
extern "C" u32 battle_func_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e328u));
    *reinterpret_cast<u32*>(0x44e328u) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x002c0110, 24)
extern "C" u32 engine_func_002c0110(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x002c2b1c, 24)
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x8000u);
    u32 t2 = (t1 + 0x28c0u);
    return t2;
}

// DECOMP_FUNC(0x002c2bd0, 24)
extern "C" u32 script_vm_func_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x2u));
    u32 t1 = (0x4d9758u + (t0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x10u)));
    return t2;
}

// DECOMP_FUNC(0x002cc1f4, 24)
extern "C" u32 camp_func_002cc1f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    u32 t1 = (t0 + (a0 << 0x6u));
    u32 t2 = (t1 + 0x4d0u);
    return t2;
}

// DECOMP_FUNC(0x002ccb60, 24)
extern "C" u32 camp_func_002ccb60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daf8u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002cf68c, 24)
extern "C" u32 camp_func_002cf68c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf4u)));
    return t2;
}

// DECOMP_FUNC(0x002cf6a4, 24)
extern "C" u32 camp_func_002cf6a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf3u)));
    return t2;
}

// DECOMP_FUNC(0x002cf6bc, 24)
extern "C" u32 camp_func_002cf6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xc7u)));
    return t2;
}

// DECOMP_FUNC(0x002d1c1c, 24)
extern "C" u32 script_vm_func_002d1c1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447060u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0xbu)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002d652c, 24)
extern "C" u32 ui_func_002d652c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dfc0u));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x5f2u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x002d8dd8, 24)
extern "C" u32 camp_func_002d8dd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x66cu)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002d963c, 24)
extern "C" u32 camp_func_002d963c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1200u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xfcu)));
    return t2;
}

// DECOMP_FUNC(0x002d9654, 24)
extern "C" u32 camp_func_002d9654(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002efee8, 24)
extern "C" u32 camp_func_002efee8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x900u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x80u)));
    return t2;
}

// DECOMP_FUNC(0x002eff00, 24)
extern "C" u32 camp_func_002eff00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf5u)));
    return t2;
}

// DECOMP_FUNC(0x002eff18, 24)
extern "C" u32 ui_func_002eff18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44dc50u));
    *reinterpret_cast<u8*>((t0 + 0x8u)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x00254840, 28)
extern "C" u32 camp_func_00254840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x388u);
    *reinterpret_cast<u16*>((t2 + 0x24u)) = static_cast<u16>(a0);
    return a0;
}

// DECOMP_FUNC(0x00259490, 28)
extern "C" u32 func_00259490(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x30u)) = static_cast<u8>(t1); }
    return t0;
}

// DECOMP_FUNC(0x00259a38, 28)
extern "C" u32 camp_func_00259a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x3a4u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00259a54, 28)
extern "C" u32 camp_func_00259a54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x3a8u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x0025a0b4, 28)
extern "C" u32 script_vm_func_0025a0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43dcb0u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x600u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0x50u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0025c508, 28)
extern "C" u32 func_0025c508(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x5400u);
    u32 t2 = (t1 + 0xdcu);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a1);
    return t2;
}

// DECOMP_FUNC(0x002631a4, 28)
extern "C" u32 camp_func_002631a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x388u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0x24u)));
    return t3;
}

// DECOMP_FUNC(0x00276ba4, 28)
extern "C" u32 script_vm_func_00276ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    *reinterpret_cast<u32*>((t0 + 0x30u)) = static_cast<u32>(0x1u);
    *reinterpret_cast<u32*>((t0 + 0x38u)) = static_cast<u32>(0x1u);
    return t0;
}

// DECOMP_FUNC(0x0027d6e4, 28)
extern "C" u32 __h18_lift_0027d6e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d6e4");
extern "C" u32 __h18_lift_0027d6e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x44cdf0u;
    r3 = _cfg_rd32(r3);
    r12 = (r3) + (0xcu);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    _cfg_wr32((r3 + 0x18u), s[0]);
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

// DECOMP_FUNC(0x0027dbfc, 28)
extern "C" u32 script_vm_func_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0xd8u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    return t3;
}

// DECOMP_FUNC(0x0027dd78, 28)
extern "C" u32 __h18_lift_0027dd78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd78");
extern "C" u32 __h18_lift_0027dd78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44ea58u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r1 + 0x4u));
    if (Z) { r0 = _cfg_rd32((r0 + 0x80u)); }
    if (!Z) { r0 = _cfg_rd32((r0 + 0x84u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027dd94, 28)
extern "C" u32 script_vm_func_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0xd8u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x00289fc0, 28)
extern "C" u32 unite_func_00289fc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s8*>(0x43da28u));
    u32 t1 = (static_cast<s32>(t0) > static_cast<s32>(0x0u)) ? (0x1u) : (t0);
    u32 t2 = (static_cast<s32>(t0) <= static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0028df54, 28)
extern "C" uint32_t battle_func_0028df54(uint32_t value) {
    auto* const state = *reinterpret_cast<uint8_t* volatile*>(0x0044deb8);
    auto* const bytes = reinterpret_cast<volatile uint8_t*>(state);
    bytes[0x3b] = 0;
    *reinterpret_cast<volatile uint32_t*>(bytes + 0xa8) = value;
    return value;
}

// DECOMP_FUNC(0x00290a4c, 28)
extern "C" u32 camp_func_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f000u);
    u32 t2 = (t1 + 0x4e0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00292e94, 28)
extern "C" u32 script_vm_func_00292e94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f400u);
    u32 t2 = (t1 + 0xdcu);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x002958a0, 28)
extern "C" u32 script_vm_func_002958a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434210u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x200u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf4u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00295f90, 28)
extern "C" u32 script_vm_func_00295f90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9000u);
    u32 t2 = (t1 + 0x870u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00297688, 28)
extern "C" u32 camp_func_00297688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24000u);
    u32 t2 = (t1 + 0xbb0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    return t3;
}

// DECOMP_FUNC(0x0029a020, 28)
extern "C" u32 engine_func_0029a020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1c00u);
    u32 t2 = (t1 + 0x2a4u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029c74c, 28)
extern "C" u32 camp_func_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1c00u);
    u32 t2 = (t1 + 0x2b8u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029c768, 28)
extern "C" u32 script_vm_func_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = (t1 + 0x62u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029e2b0, 28)
extern "C" u32 camp_func_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2e8u)));
    u32 t3 = static_cast<u32>(static_cast<s8>(t2));
    return t3;
}

// DECOMP_FUNC(0x0029eb14, 28)
extern "C" u32 ui_func_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = (t1 + 0x61u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x002a7540, 28)
extern "C" u32 __h18_lift_002a7540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a7540");
extern "C" u32 __h18_lift_002a7540(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e188u;
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr8((r2 + 0xa26u), r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r1 + 0xa26u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b49d8, 28)
extern "C" u32 script_vm_func_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 < 0x43u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x2b49f0u))) : (a1);
    u32 t1 = (a0 < 0x43u) ? ((t0 + (a0 << 0x4u))) : (a0);
    u32 t2 = (a0 < 0x43u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x4u)))) : (t1);
    u32 t3 = (a0 >= 0x43u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002b6e44, 28)
extern "C" u32 script_vm_func_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e128u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002bb608, 28)
extern "C" u32 func_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e380u + 0x18u)));
    u32 t1 = ((t0 & 0x7u) == 0u) ? (0x1u) : (t0);
    u32 t2 = ((t0 & 0x7u) != 0u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002c0128, 28)
extern "C" u32 script_vm_func_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (0x14u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(t1); }
    return t0;
}

// DECOMP_FUNC(0x002c1f28, 28)
extern "C" int32_t engine_func_002c1f28() {
    auto globals = reinterpret_cast<const uint8_t*>(0x0043e0b8);
    auto enabled = *reinterpret_cast<const int32_t*>(globals + 4);
    if (enabled < 0) {
        return *reinterpret_cast<const int8_t*>(globals);
    }
    return 0;
}

// DECOMP_FUNC(0x002c31bc, 28)
extern "C" u32 engine_func_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x465170u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((0x465170u + 0x8u)))) : (0x465170u);
    u32 t2 = (t0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xcu)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002cd6a0, 28)
extern "C" u32 func_002cd6a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x14u)) = static_cast<u32>(0x4u);
    *reinterpret_cast<u16*>((t0 + 0x18u)) = static_cast<u16>(a0);
    return a0;
}

// DECOMP_FUNC(0x002cdb50, 28)
extern "C" u32 __h18_lift_002cdb50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cdb50");
extern "C" u32 __h18_lift_002cdb50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cdcc4, 28)
extern "C" u32 camp_func_002cdcc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1000u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x158u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002cf4c4, 28)
extern "C" u32 __h18_lift_002cf4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cf4c4");
extern "C" u32 __h18_lift_002cf4c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x43dd20u;
    r2 = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x400u);
    r2 = (r2) + (0x3ecu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d73f4, 28)
extern "C" u32 camp_func_002d73f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daf8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x40u)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002d8df0, 28)
extern "C" u32 camp_func_002d8df0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1000u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x154u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002de940, 28)
extern "C" u32 __h18_lift_002de940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002de940");
extern "C" u32 __h18_lift_002de940(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    s[1] = 0x0u;
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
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

// DECOMP_FUNC(0x002df468, 28)
extern "C" u32 __h18_lift_002df468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002df468");
extern "C" u32 __h18_lift_002df468(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    s[1] = 0x3f800000u;
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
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

// DECOMP_FUNC(0x002e05bc, 28)
extern "C" u32 __h18_lift_002e05bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e05bc");
extern "C" u32 __h18_lift_002e05bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44de98u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr8((r0 + 0x3bu), r1);
    _cfg_wr32((r0 + 0xa8u), s[0]);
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

// DECOMP_FUNC(0x002e80f8, 28)
extern "C" u32 __h18_lift_002e80f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e80f8");
extern "C" u32 __h18_lift_002e80f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    s[1] = 0x3f800000u;
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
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

// DECOMP_FUNC(0x002594ac, 32)
extern "C" u32 ui_func_002594ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x43e2a8u + 0x2u)) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x18u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x43e2a8u + 0x18u)) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x00259a18, 32)
extern "C" u32 camp_func_00259a18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x88u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x24b26u)));
    return t2;
}

// DECOMP_FUNC(0x0026b7cc, 32)
extern "C" u32 __h18_lift_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7cc");
extern "C" u32 __h18_lift_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da28u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273a78, 32)
extern "C" u32 script_vm_func_00273a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    u32 t2 = (t1 != 0xffu) ? (0x1u) : (t1);
    u32 t3 = (t1 == 0xffu) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002892a0, 32)
extern "C" u32 __h18_lift_002892a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002892a0");
extern "C" u32 __h18_lift_002892a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44db88u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002897dc, 32)
extern "C" u32 __h18_lift_002897dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897dc");
extern "C" u32 __h18_lift_002897dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x49fd14u;
    r12 = (~(0x0u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r12);
    }
    r12 = (r3) + (0x10u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    }
    _cfg_wr32((r3 + 0xcu), r2);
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

// DECOMP_FUNC(0x0029c68c, 32)
extern "C" u32 __h18_lift_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c68c");
extern "C" u32 __h18_lift_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a0f68, 32)
extern "C" u32 camp_func_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1c00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x264u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x002a5058, 32)
extern "C" u32 __h18_lift_002a5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5058");
extern "C" u32 __h18_lift_002a5058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44ea58u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) + (0x88u);
    r2 = (r0) + (0x590u);
    r0 = (r0) + (0x80u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb420, 32)
extern "C" u32 func_002bb420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e380u + 0x18u)));
    u32 t1 = (t0 & 0x7u);
    u32 t2 = (t1 == 0x2u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x2u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002c43d4, 32)
extern "C" u32 func_002c43d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4650a0u + 0x8u)));
    u32 t1 = (a0 != 0x0u) ? ((t0 | 0x1u)) : (t0);
    u32 t2 = (a0 == 0x0u) ? ((t1 & ~(0x1u))) : (t1);
    *reinterpret_cast<u32*>((0x4650a0u + 0x8u)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x002c8b0c, 32)
extern "C" u32 func_002c8b0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e58u));
    u32 t1 = (t0 + 0xe00u);
    *reinterpret_cast<u16*>((t1 + 0x3eu)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t1 + 0x40u)) = static_cast<u16>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x002dfab4, 32)
extern "C" u32 script_vm_func_002dfab4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x2u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x2u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002e313c, 32)
extern "C" u32 script_vm_func_002e313c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0xdu) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0xdu) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002ed564, 32)
extern "C" u32 __h18_lift_002ed564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ed564");
extern "C" u32 __h18_lift_002ed564(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dc20u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f3570, 32)
extern "C" u32 func_002f3570(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447060u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xc8u)));
    u32 t2 = (static_cast<s32>(t1) < static_cast<s32>(0x3f000000u)) ? (0x0u) : (t1);
    u32 t3 = (static_cast<s32>(t1) >= static_cast<s32>(0x3f000000u)) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002f3aac, 32)
extern "C" u32 func_002f3aac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a48u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4u)));
    u32 t2 = (t1 != 0x0u) ? (0x0u) : (t1);
    u32 t3 = (t1 == 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002f463c, 32)
extern "C" u32 __h18_lift_002f463c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f463c");
extern "C" u32 __h18_lift_002f463c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = r1;
    r2 = 0x447e88u;
    r1 = _cfg_rd32(r2);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x54u), r0);
    _cfg_wr32((r1 + 0x58u), s[0]);
    return r0;
    return r0;
}
