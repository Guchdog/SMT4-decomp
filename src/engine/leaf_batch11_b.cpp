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


// DECOMP_FUNC(0x002a1a90, 56)
extern "C" u32 __h18_lift_002a1a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1a90");
extern "C" u32 __h18_lift_002a1a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    r1 = _b + 48u;
    }
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x14u), s[6]);
    _cfg_wr32((r0 + 0x10u), s[7]);
    _cfg_wr32((r0 + 0x2cu), s[8]);
    _cfg_wr32((r0 + 0x28u), s[9]);
    _cfg_wr32((r0 + 0x24u), s[10]);
    _cfg_wr32((r0 + 0x20u), s[11]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a37a4, 56)
extern "C" u32 __h18_lift_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a37a4");
extern "C" u32 __h18_lift_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    r1 = _b + 48u;
    }
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[9]) * _cfg_f32(s[13])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[10]) * _cfg_f32(s[14])));
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    s[15] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    _cfg_wr32(_b + 48u, s[12]);
    _cfg_wr32(_b + 52u, s[13]);
    _cfg_wr32(_b + 56u, s[14]);
    _cfg_wr32(_b + 60u, s[15]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d5644, 56)
extern "C" u32 camp_func_002d5644(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x465278u + 0x10u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u16*>((0x465278u + 0x2u)) = static_cast<u16>(0x2du);
    *reinterpret_cast<u16*>((0x465278u + 0x6u)) = static_cast<u16>(0x2du);
    *reinterpret_cast<u16*>((0x465278u + 0xau)) = static_cast<u16>(0x2du);
    *reinterpret_cast<u16*>((0x465278u + 0xeu)) = static_cast<u16>(0x2du);
    return 0x465278u;
}

// DECOMP_FUNC(0x003f61f0, 56)
extern "C" u32 __h18_lift_003f61f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f61f0");
extern "C" u32 __h18_lift_003f61f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = 0x400008au;
    r0 = 0x0u;
    r0 = r0;
    r0 = 0x44e948u;
    { u32 _a = r0; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023afb4, 60)
extern "C" u32 __h18_lift_0023afb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023afb4");
extern "C" u32 __h18_lift_0023afb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    r1 = _b + 48u;
    }
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x20u), s[4]);
    _cfg_wr32((r0 + 0x1cu), s[5]);
    _cfg_wr32((r0 + 0x18u), s[6]);
    _cfg_wr32((r0 + 0x14u), s[7]);
    _cfg_wr32((r0 + 0x30u), s[8]);
    _cfg_wr32((r0 + 0x2cu), s[9]);
    _cfg_wr32((r0 + 0x28u), s[10]);
    _cfg_wr32((r0 + 0x24u), s[11]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a4b4c, 60)
extern "C" u32 __h18_lift_002a4b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4b4c");
extern "C" u32 __h18_lift_002a4b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (r2) + (0x8u);
    r0 = (r0) - (0x1400u);
    r1 = (r12) * (r1);
    r0 = _cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { r0 = 0x4u; }
    r2 = (r3) + (0x1fu);
    r0 = (r1) * (r0);
    r1 = (r2) & ~(0x1fu);
    r1 = (r1) + (r0);
    r1 = (r1) + (0x1fu);
    r1 = (r1) & ~(0x1fu);
    r1 = (r1) + (r0);
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ad6d8, 60)
extern "C" u32 __h18_lift_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8");
extern "C" u32 __h18_lift_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[9]) * _cfg_f32(s[13])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[10]) * _cfg_f32(s[14])));
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x4u), s[7]);
    _cfg_wr32((r0 + 0x8u), s[11]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00353124, 60)
extern "C" u32 __h18_lift_00353124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00353124");
extern "C" u32 __h18_lift_00353124(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr8((r0 + 0x28u), r3);
    r3 = (r0) + (0x2cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003531ac, 60)
extern "C" u32 __h18_lift_003531ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003531ac");
extern "C" u32 __h18_lift_003531ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr8((r0 + 0x28u), r3);
    r3 = (r0) + (0x2cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015f6d4, 64)
extern "C" u32 __h18_lift_0015f6d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0015f6d4");
extern "C" u32 __h18_lift_0015f6d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[12]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[12]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[12]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[12]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[13]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[13]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[13]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[13]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[14]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[14]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[14]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[14]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dc708, 64)
extern "C" u32 __h18_lift_001dc708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dc708");
extern "C" u32 __h18_lift_001dc708(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd8((r0 + 0x3bu));
    r3 = (r0) + (0x20u);
    _cfg_wr8((r2 + r3), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = _cfg_rd32((r0 + 0xa8u));
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x3cu), r2);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00256ed8, 64)
extern "C" u32 __h18_lift_00256ed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00256ed8");
extern "C" u32 __h18_lift_00256ed8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[12]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[12]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[12]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[12]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[13]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[13]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[13]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[13]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[14]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[14]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[14]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[14]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b254, 64)
extern "C" u32 __h18_lift_0035b254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b254");
extern "C" u32 __h18_lift_0035b254(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r12 = 0x7u; }
    if (!Z && (N == V)) { _cfg_wr8((r2 + 0x8u), r3); }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r12); }
    r1 = _cfg_rd32(r1);
    if (!Z && (N == V)) { r12 = 0x2eu; }
    if (!Z && (N == V)) { _cfg_wr16((r1 + 0xau), r12); }
    if (Z || (N != V)) { _cfg_wr8((r1 + 0xau), r3); }
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bf8c, 64)
extern "C" u32 __h18_lift_0035bf8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bf8c");
extern "C" u32 __h18_lift_0035bf8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r12 = 0x11u; }
    if (!Z && (N == V)) { _cfg_wr8((r2 + 0x8u), r3); }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r12); }
    r1 = _cfg_rd32(r1);
    if (!Z && (N == V)) { r12 = 0x5eu; }
    if (!Z && (N == V)) { _cfg_wr16((r1 + 0xau), r12); }
    if (Z || (N != V)) { _cfg_wr8((r1 + 0xau), r3); }
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f28f8, 68)
extern "C" u32 __h18_lift_002f28f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f28f8");
extern "C" u32 __h18_lift_002f28f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[0]);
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

// DECOMP_FUNC(0x00121ed8, 72)
extern "C" void engine_func_00121ed8(volatile u8* record) {
    *reinterpret_cast<volatile u32*>(record) = 0;
    *reinterpret_cast<volatile u32*>(record + 4) = 0;
    record[8] = 0;
    *reinterpret_cast<volatile u32*>(record + 0x0c) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x10) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x14) = 0;
    record[0x18] = 0;
    record[0x19] = 0;
    record[0x1a] = 0;
    *reinterpret_cast<volatile u16*>(record + 0x1c) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x1e) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x22) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x26) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x2a) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x2e) = 0;
    *reinterpret_cast<volatile u32*>(record + 0x32) = 0;
}

// DECOMP_FUNC(0x0013d938, 72)
extern "C" u32 __h18_lift_0013d938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013d938");
extern "C" u32 __h18_lift_0013d938(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x20u;
    _cfg_wr32((r0 + 0x4u), r2);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (C) { r2 = r3; }
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x4u), r1);
    r2 = (r2) + (0x1fu);
    r2 = (r2) & ~(0x1fu);
    r2 = (r2) + (0x860u);
    _cfg_wr32(r0, r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C) { r1 = r2; }
    _cfg_wr32((r0 + 0x8u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296f18, 72)
extern "C" __attribute__((minsize)) void ui_func_00296f18(volatile u8* block, s32 start, s32 metadata) {
    auto* const words = reinterpret_cast<volatile u32*>(block);
    words[7] = static_cast<u32>(metadata);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[8] = 0;
    words[4] = static_cast<u32>(start);
    words[5] = 2;
    words[9] = 0;
    words[6] = static_cast<u32>(start);
    const s32 clamped_start = start <= 0 ? 0 : start;
    words[6] = static_cast<u32>(clamped_start);
    words[0] = 6;
}

// DECOMP_FUNC(0x002b7aa8, 72)
extern "C" u32 __h18_lift_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8");
extern "C" u32 __h18_lift_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r1 + 0x10u));
    s[2] = _cfg_rd32((r1 + 0x20u));
    s[3] = _cfg_rd32((r1 + 0x30u));
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[5] = _cfg_rd32((r1 + 0x14u));
    s[6] = _cfg_rd32((r1 + 0x24u));
    s[7] = _cfg_rd32((r1 + 0x34u));
    s[8] = _cfg_rd32((r1 + 0x8u));
    s[9] = _cfg_rd32((r1 + 0x18u));
    s[10] = _cfg_rd32((r1 + 0x28u));
    s[11] = _cfg_rd32((r1 + 0x38u));
    s[12] = _cfg_rd32((r1 + 0xcu));
    s[13] = _cfg_rd32((r1 + 0x1cu));
    s[14] = _cfg_rd32((r1 + 0x2cu));
    s[15] = _cfg_rd32((r1 + 0x3cu));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    _cfg_wr32(_b + 48u, s[12]);
    _cfg_wr32(_b + 52u, s[13]);
    _cfg_wr32(_b + 56u, s[14]);
    _cfg_wr32(_b + 60u, s[15]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00127fe8, 76)
extern "C" u32 __h18_lift_00127fe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00127fe8");
extern "C" u32 __h18_lift_00127fe8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_get_tls();
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x3cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001285c4, 76)
extern "C" __attribute__((minsize)) void func_001285c4(s16* calibration) {
    if (calibration[0] < 40) calibration[0] = 40;
    if (calibration[1] < 36) calibration[1] = 36;
    s32 maximum;
#if defined(__arm__)
    asm volatile("mov %0, #145" : "=r"(maximum));
#else
    maximum = 145;
#endif
    if (calibration[3] > maximum) calibration[3] = static_cast<s16>(maximum);
    if (calibration[4] > maximum) calibration[4] = static_cast<s16>(maximum);
    if (calibration[5] > maximum) calibration[5] = static_cast<s16>(maximum);
}

// DECOMP_FUNC(0x0023aff0, 76)
extern "C" u32 __h18_lift_0023aff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023aff0");
extern "C" u32 __h18_lift_0023aff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    s[12] = _cfg_rd32(_b + 48u);
    s[13] = _cfg_rd32(_b + 52u);
    s[14] = _cfg_rd32(_b + 56u);
    s[15] = _cfg_rd32(_b + 60u);
    r1 = _b + 64u;
    }
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x20u), s[4]);
    _cfg_wr32((r0 + 0x1cu), s[5]);
    _cfg_wr32((r0 + 0x18u), s[6]);
    _cfg_wr32((r0 + 0x14u), s[7]);
    _cfg_wr32((r0 + 0x30u), s[8]);
    _cfg_wr32((r0 + 0x2cu), s[9]);
    _cfg_wr32((r0 + 0x28u), s[10]);
    _cfg_wr32((r0 + 0x24u), s[11]);
    _cfg_wr32((r0 + 0x40u), s[12]);
    _cfg_wr32((r0 + 0x3cu), s[13]);
    _cfg_wr32((r0 + 0x38u), s[14]);
    _cfg_wr32((r0 + 0x34u), s[15]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245e2c, 76)
extern "C" u32 __h18_lift_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245e2c");
extern "C" u32 __h18_lift_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    r0 = 0x0u;
    if (!C) { switch (r1) { case 0u: goto L_00245e3c; case 1u: goto L_00245e3c; case 2u: goto L_00245e3c; case 3u: goto L_00245e3c; case 4u: goto L_00245e3c; case 5u: goto L_00245e3c; case 6u: goto L_00245e3c; case 7u: goto L_00245e70; case 8u: goto L_00245e70; case 9u: goto L_00245e70; case 10u: goto L_00245e70; case 11u: goto L_00245e70; default: break; } }
L_00245e3c:;
    return r0;
L_00245e70:;
    r0 = (~(0x2u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00286700, 76)
extern "C" u32 __h18_lift_00286700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00286700");
extern "C" u32 __h18_lift_00286700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r3 = 0x3f800000u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r2);
    r12 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0xcu), r12);
    { u32 _a = (r0 + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x18u), r2);
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x20u), r2);
    _cfg_wr32((r0 + 0x1cu), r12);
    { u32 _a = (r0 + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = _cfg_rd32((r1 + 0x8u));
    r12 = (r0) + (0x2cu);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x34u), r2);
    { u32 _a = (r0 + 0x38u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1b4c, 76)
extern "C" u32 __h18_lift_002a1b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1b4c");
extern "C" u32 __h18_lift_002a1b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    s[12] = _cfg_rd32(_b + 48u);
    s[13] = _cfg_rd32(_b + 52u);
    s[14] = _cfg_rd32(_b + 56u);
    s[15] = _cfg_rd32(_b + 60u);
    r1 = _b + 64u;
    }
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x20u), s[4]);
    _cfg_wr32((r0 + 0x1cu), s[5]);
    _cfg_wr32((r0 + 0x18u), s[6]);
    _cfg_wr32((r0 + 0x14u), s[7]);
    _cfg_wr32((r0 + 0x30u), s[8]);
    _cfg_wr32((r0 + 0x2cu), s[9]);
    _cfg_wr32((r0 + 0x28u), s[10]);
    _cfg_wr32((r0 + 0x24u), s[11]);
    _cfg_wr32((r0 + 0x40u), s[12]);
    _cfg_wr32((r0 + 0x3cu), s[13]);
    _cfg_wr32((r0 + 0x38u), s[14]);
    _cfg_wr32((r0 + 0x34u), s[15]);
    return r0;
    return r0;
}
