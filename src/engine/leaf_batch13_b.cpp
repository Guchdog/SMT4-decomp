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


// DECOMP_FUNC(0x0023c22c, 72)
extern "C" u32 func_0023c22c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 + 0x4400u);
    u32 t2 = (t1 + 0xa8u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = ((t3 & 0x4u) != 0u) ? (0x0u) : (t3);
    if ((t3 & 0x4u) != 0u) return t4;
    u32 t5 = (a2 + (a2 << 0x2u));
    u32 t6 = (a1 + (t5 << 0x1u));
    u32 t7 = (t6 + 0x900u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t7 + 0xd4u)));
    u32 t9 = (t8 + a3);
    if (static_cast<s32>(t9) >= static_cast<s32>(0x0u)) { *reinterpret_cast<u16*>((t7 + 0xd4u)) = static_cast<u16>(t9); }
    if (static_cast<s32>(t9) < static_cast<s32>(0x0u)) { *reinterpret_cast<u16*>((t7 + 0xd4u)) = static_cast<u16>(0x0u); }
    u32 t10 = (static_cast<s32>(t9) < static_cast<s32>(0x0u)) ? (0x1u) : (0x0u);
    return t10;
}
// DECOMP_FUNC(0x002aa268, 72)
extern "C" __attribute__((minsize)) u32 camp_func_002aa268(
    u8* record, u32 index, u32 selector) {
    auto* const bytes = reinterpret_cast<volatile u8*>(record);
    const u32 table_address =
        *reinterpret_cast<volatile const u32*>(bytes + 0x64);
    if (table_address == 0) {
        return reinterpret_cast<u32>(record);
    }

    *reinterpret_cast<volatile u16*>(bytes + 0x68) = static_cast<u16>(index);
    *reinterpret_cast<volatile u16*>(bytes + 0x6A) = 0;
    bytes[0x88] = 0;
    bytes[0x8A] = 0;
    bytes[0x6C] = static_cast<u8>(selector);

    const u32 word_index = index * 3u + (selector == 0 ? 0u : 1u);
    const u32 selected_address = table_address + word_index * 4u;
    const u32 selected_value =
        *reinterpret_cast<volatile const u32*>(selected_address);
    *reinterpret_cast<volatile u32*>(bytes + 0x24) = selected_value;
    *reinterpret_cast<volatile u32*>(bytes + 0x28) = selected_value;
    *reinterpret_cast<volatile u32*>(bytes + 0x2C) = selected_value;
    return reinterpret_cast<u32>(record);
}

// DECOMP_FUNC(0x0034ef74, 72)
extern "C" u32 __h18_lift_0034ef74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ef74");
extern "C" u32 __h18_lift_0034ef74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x58u));
    r2 = _cfg_rd32((r0 + 0x5cu));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_0034efb4; }
    r1 = _cfg_rd32((r0 + 0x5cu));
    r1 = (r1) & (0x3u);
    r1 = (r1) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r1 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034efb4; }
    r1 = _cfg_rd32((r0 + 0x5cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x5cu), r1);
    r0 = 0x1u;
    return r0;
L_0034efb4:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001579d8, 76)
extern "C" u32 __h18_lift_001579d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001579d8");
extern "C" u32 __h18_lift_001579d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { return r0; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_001579ec:;
    r4 = _cfg_rd8((r2 - 0x44u));
    r3 = r2;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r12 = r2;
    if (Z) { goto L_00157a10; }
    r4 = _cfg_rd16((r3 - 0x38u));
    r4 = (r4) | (r1);
    _cfg_wr16((r3 - 0x38u), r4);
L_00157a10:;
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_001579ec; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d568, 76)
extern "C" u32 __h18_lift_0015d568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d568");
extern "C" u32 __h18_lift_0015d568(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x56u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015d5b0; }
    r2 = 0x0u;
    _cfg_wr8((r0 + 0x56u), r2);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x10u), r2);
    r1 = _cfg_rd8((r0 + 0x55u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_0015d5b0; }
L_0015d59c:;
    r12 = (r0) + ((r3 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r12 + 0x1cu), r2);
    if (!Z) { goto L_0015d59c; }
L_0015d5b0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ee3ac, 76)
extern "C" u32 __h18_lift_001ee3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee3ac");
extern "C" u32 __h18_lift_001ee3ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 << 23u);
    r0 = (r0 >> 28u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001ee3f0; case 1u: goto L_001ee3e8; case 2u: goto L_001ee3f0; case 3u: goto L_001ee3e8; case 4u: goto L_001ee3f0; case 5u: goto L_001ee3e8; case 6u: goto L_001ee3e8; case 7u: goto L_001ee3f0; case 8u: goto L_001ee3e8; default: break; } }
    goto L_001ee3f0;
L_001ee3e8:;
    r0 = 0x1u;
    return r0;
L_001ee3f0:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00232ab4, 76)
extern "C" u32 __h18_lift_00232ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232ab4");
extern "C" u32 __h18_lift_00232ab4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r2);
    r3 = _cfg_rd8((r2 + 0xcu));
    r12 = _cfg_rd8((r1 + 0xcu));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00232afc; }
    r3 = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r2, r3);
    r2 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32(r0, r1);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r1 + 0x8u), s[0]);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r2 + 0x8u), r0);
    r0 = _cfg_rd32(r2);
    _cfg_wr32((r0 + 0x8u), r2);
L_00232afc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00248744, 76)
extern "C" u32 func_00248744(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x34u)));
    *reinterpret_cast<u16*>(a1) = static_cast<u16>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x36u)));
    *reinterpret_cast<u16*>((a1 + 0x2u)) = static_cast<u16>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x38u)));
    *reinterpret_cast<u16*>((a1 + 0x4u)) = static_cast<u16>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x3au)));
    *reinterpret_cast<u16*>((a1 + 0x6u)) = static_cast<u16>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x3cu)));
    *reinterpret_cast<u16*>((a1 + 0x8u)) = static_cast<u16>(t4);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x3eu)));
    *reinterpret_cast<u16*>((a1 + 0xau)) = static_cast<u16>(t5);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x40u)));
    *reinterpret_cast<u16*>((a1 + 0xcu)) = static_cast<u16>(t6);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x42u)));
    *reinterpret_cast<u16*>((a1 + 0xeu)) = static_cast<u16>(t7);
    return t7;
}

// DECOMP_FUNC(0x002acb8c, 76)
extern "C" u32 __h18_lift_002acb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acb8c");
extern "C" u32 __h18_lift_002acb8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    r0 = r2;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_002acbd0; }
L_002acba4:;
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    _cfg_wr32((r3 + 0x4u), r4);
    _cfg_wr32(r4, r3);
    r2 = _cfg_rd32(r12);
    r2 = (r2) - (0x1u);
    _cfg_wr32(r12, r2);
    _cfg_wr32(r1, r5);
    _cfg_wr32((r1 + 0x4u), r5);
    r1 = r3;
    if (!Z) { goto L_002acba4; }
L_002acbd0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb170, 76)
extern "C" u32 __h18_lift_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb170");
extern "C" u32 __h18_lift_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002bb1b4; }
L_002bb188:;
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    _cfg_wr32((r2 + 0x4u), r12);
    _cfg_wr32(r12, r2);
    r12 = _cfg_rd32(r3);
    r12 = (r12) - (0x1u);
    _cfg_wr32(r3, r12);
    _cfg_wr32(r1, r4);
    _cfg_wr32((r1 + 0x4u), r4);
    r1 = r2;
    if (!Z) { goto L_002bb188; }
L_002bb1b4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c32f8, 76)
extern "C" __attribute__((minsize)) u32 camp_func_002c32f8(
    u8* group, u32 table, u32 count, u32 reg_word,
    u32 stack_0, u32 stack_1, u32 stack_2,
    u32 stack_3, u32 stack_4, u32 stack_5, u32 stack_6) {
    auto* const halfwords = reinterpret_cast<u16*>(group);
    halfwords[0] = static_cast<u16>(count);
    halfwords[1] = static_cast<u16>(stack_0);
    halfwords[2] = static_cast<u16>(stack_2);
    halfwords[3] = static_cast<u16>(stack_4);
    halfwords[4] = static_cast<u16>(stack_6);

    auto* const words = reinterpret_cast<u32*>(group);
    words[3] = table;
    words[4] = reg_word;
    words[5] = stack_1;
    words[6] = stack_3;
    words[7] = stack_5;
    return reinterpret_cast<u32>(group + 0x14);
}

// DECOMP_FUNC(0x00377ba4, 76)
extern "C" u32 __h18_lift_00377ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377ba4");
extern "C" u32 __h18_lift_00377ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2800u);
    r0 = (r0) + (0x17cu);
    r0 = _cfg_rd32(r0);
    r0 = r0;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00377bec; }
    r1 = (r1) + (0x2800u);
    r1 = (r1) + (0x17cu);
    r2 = 0x0u;
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_00377be8; }
    _cfg_wr32(r1, r2);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00377bec; }
L_00377be8:;
    _cfg_wr32(r0, r2);
L_00377bec:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00378f44, 76)
extern "C" u32 __h18_lift_00378f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00378f44");
extern "C" u32 __h18_lift_00378f44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x5eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00378f8c; }
    r2 = 0x0u;
    _cfg_wr8((r0 + 0x5eu), r2);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    _cfg_wr32((r0 + 0x18u), r2);
    r1 = _cfg_rd8((r0 + 0x5du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_00378f8c; }
L_00378f78:;
    r12 = (r0) + ((r3 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r12 + 0x24u), r2);
    if (!Z) { goto L_00378f78; }
L_00378f8c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bb14, 76)
extern "C" u32 __h18_lift_0037bb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bb14");
extern "C" u32 __h18_lift_0037bb14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32((r12 + 0x4u));
    r3 = 0x80u;
    r0 = 0x0u;
L_0037bb28:;
    r2 = (r12) + (0x4u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_0037bb58; }
    r4 = _cfg_rd8((r1 - 0x54u));
    r2 = _cfg_rd32((r1 - 0x9cu));
    r2 = (r2) + (r4);
    { s32 _sv = static_cast<s32>(r2); r2 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r1) - (0xecu); }
    r1 = _cfg_rd32(r1);
    if (!Z && (N == V)) { r3 = r2; }
    goto L_0037bb28;
L_0037bb58:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0170, 76)
extern "C" void func_003b0170(u32* destination, const u32* source) {
    destination[0x1c / 4] = source[0x1c / 4];
    destination[0x20 / 4] = source[0x20 / 4];
    destination[0x24 / 4] = source[0x24 / 4];
    destination[0x28 / 4] = source[0x28 / 4];
    destination[0x2c / 4] = source[0x2c / 4];
    destination[0x30 / 4] = source[0x30 / 4];
    destination[0x18 / 4] = source[0x18 / 4];
    destination[1] = source[1];
    destination[2] = source[2];
}

// DECOMP_FUNC(0x00128574, 80)
extern "C" u32 __h18_lift_00128574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128574");
extern "C" u32 __h18_lift_00128574(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0xcu);
    r0 = r0;
    r3 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x91u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x91u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001285b0; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0xau), r2); }
    if (!Z) { goto L_001285ac; }
    (void)_cfg_sub_f(r1, 0x24u, N, Z, C, V);
    if (N != V) { r1 = 0x24u; }
    _cfg_wr16((r0 + 0x2u), r1);
    _cfg_wr16((r0 + 0x8u), r2);
L_001285ac:;
    return r0;
L_001285b0:;
    (void)_cfg_sub_f(r1, 0x28u, N, Z, C, V);
    if (N != V) { r1 = 0x28u; }
    _cfg_wr16(r0, r1);
    _cfg_wr16((r0 + 0x6u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015a3a4, 80)
extern "C" u32 func_0015a3a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x4u)));
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((a1 + 0x8u)));
    *reinterpret_cast<u16*>((a0 + 0x14u)) = static_cast<u16>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x68u)));
    u32 t4 = (a0 + 0xcu);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    *reinterpret_cast<u32*>((t3 + 0x14u)) = static_cast<u32>(t5);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x4u)));
    *reinterpret_cast<u32*>((t3 + 0x18u)) = static_cast<u32>(t6);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t4 + 0x8u)));
    *reinterpret_cast<u16*>((t3 + 0x1cu)) = static_cast<u16>(t7);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x6cu)));
    u32 t9 = (t8 | 0x10u);
    *reinterpret_cast<u16*>((t3 + 0x6cu)) = static_cast<u16>(t9);
    return t3;
}

// DECOMP_FUNC(0x00238d84, 80)
extern "C" u32 __h18_lift_00238d84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238d84");
extern "C" u32 __h18_lift_00238d84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = _cfg_rd32(r0);
    r12 = 0x1u;
L_00238d90:;
    r3 = (r2) + (0x8u);
    r2 = _cfg_rd32((r2 + 0xcu));
    goto L_00238dc4;
L_00238d9c:;
    r4 = _cfg_rd8((r2 + 0xcu));
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00238dc0; }
    r4 = _cfg_rd8((r2 + 0xeu));
    _cfg_logic_f((r1) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r12 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_00238dc0; }
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r0, r2);
    goto L_00238d90;
L_00238dc0:;
    r2 = _cfg_rd32((r2 + 0x4u));
L_00238dc4:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_00238d9c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a22a8, 80)
extern "C" u32 __h18_lift_002a22a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a22a8");
extern "C" u32 __h18_lift_002a22a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N == V) { goto L_002a22e0; }
    s[3] = r2;
    s[2] = _cfg_rd32(r0);
    s[4] = r3;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
L_002a22e0:;
    r2 = 0x0u;
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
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

// DECOMP_FUNC(0x002ad470, 80)
extern "C" u32 __h18_lift_002ad470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad470");
extern "C" u32 __h18_lift_002ad470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!Z) { r1 = (~(0x0u)); }
    if (Z) { goto L_002ad4b4; }
L_002ad488:;
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_002ad4a4; }
    _cfg_wr32(r0, r1); r4 = 0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ad488; }
    goto L_002ad4a8;
L_002ad4a4:;
    /* nop/hint */
L_002ad4a8:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002ad4b8; }
L_002ad4b4:;
    r0 = 0x1u;
L_002ad4b8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8a18, 80)
extern "C" u32 __h18_lift_003e8a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8a18");
extern "C" u32 __h18_lift_003e8a18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32((r1 + 0x4u));
    r2 = 0x1u;
    r0 = (r1) + (0x8u);
    r12 = (r2) & ~(r12); _cfg_logic_f(r12, N, Z);
    r2 = _cfg_rd8s((r3 + 0x8u));
    if (Z) { goto L_003e8a44; }
    _cfg_wr8(r0, r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    r2 = (r2) | (0x1u);
    _cfg_wr32((r1 + 0x4u), r2);
    goto L_003e8a54;
L_003e8a44:;
    r1 = _cfg_rd8s(r0);
    r1 = (r1) | (r2); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0x1u; }
    _cfg_wr8(r0, r1);
L_003e8a54:;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120e14, 84)
extern "C" u32 __h18_lift_00120e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00120e14");
extern "C" u32 __h18_lift_00120e14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x80u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00120e50; }
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r0 + 0x68u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x74u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x78u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x7cu), s[0]);
L_00120e50:;
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x70u), r12);
    { u32 _a = (r0 + 0x68u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr8((r0 + 0x80u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023e634, 84)
extern "C" u32 script_vm_func_0023e634(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = ((t0 & 0x40u) != 0u) ? ((t0 & ~(0x40u))) : (t0);
    if ((t0 & 0x40u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t1); }
    u32 t2 = static_cast<u32>(static_cast<u16>(t1));
    u32 t3 = ((t2 & 0x80u) != 0u) ? ((t2 & ~(0x80u))) : (t2);
    if ((t2 & 0x80u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t3); }
    u32 t4 = static_cast<u32>(static_cast<u16>(t3));
    u32 t5 = ((t4 & 0x100u) != 0u) ? ((t4 & ~(0x100u))) : (t4);
    if ((t4 & 0x100u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t5); }
    u32 t6 = static_cast<u32>(static_cast<u16>(t5));
    u32 t7 = ((t6 & 0x10u) != 0u) ? ((t6 & ~(0x10u))) : (t6);
    if ((t6 & 0x10u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t7); }
    u32 t8 = static_cast<u32>(static_cast<u16>(t7));
    u32 t9 = ((t8 & 0x8u) != 0u) ? ((t8 & ~(0x8u))) : (t8);
    if ((t8 & 0x8u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t9); }
    return a0;
}

// DECOMP_FUNC(0x00257554, 84)
extern "C" u32 __h18_lift_00257554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257554");
extern "C" u32 __h18_lift_00257554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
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
    }
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[16])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[17])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[9]) * _cfg_f32(s[17])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[18])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[10]) * _cfg_f32(s[18])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[14]) * _cfg_f32(s[18])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x4u), s[7]);
    _cfg_wr32((r0 + 0x8u), s[11]);
    _cfg_wr32((r0 + 0xcu), s[15]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002575a8, 84)
extern "C" void func_002575a8(const u32* source, u32 mask, u32* destination) {
    if (mask & 1) destination[0] = source[0x1c / 4];
    if (mask & 2) destination[0] = source[0x2c / 4];
    if (mask & 4) destination[0] = source[0x28 / 4];
    if (mask & 8) destination[0] = source[0x20 / 4];
    if (mask & 0x20) destination[0] = source[0x34 / 4];
    if (mask & 0x80) destination[0] = source[0x38 / 4];
    destination[1] = source[2];
}

// DECOMP_FUNC(0x002a1a3c, 84)
extern "C" u32 __h18_lift_002a1a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1a3c");
extern "C" u32 __h18_lift_002a1a3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _b + 32u;
    }
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x14u), s[6]);
    _cfg_wr32((r0 + 0x10u), s[7]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    r1 = _b + 32u;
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b63bc, 84)
extern "C" u32 engine_func_002b63bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x1u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x2u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x3u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x4u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x5u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x6u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x7u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x9u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xau)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xbu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0xeu)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0xfu)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x10u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x11u)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x002c4b30, 84)
extern "C" u32 __h18_lift_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30");
extern "C" u32 __h18_lift_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b - 4u, lr);
    sp = _b - 4u;
    }
    r3 = r2;
    r12 = r2;
    lr = r2;
    r1 = _cfg_sub_f(r1, 0x20u, N, Z, C, V);
L_002c4b48:;
    if (C) { { u32 _b = r0; _cfg_wr32(_b + 0u, r2); _cfg_wr32(_b + 4u, r3); _cfg_wr32(_b + 8u, r12); _cfg_wr32(_b + 12u, lr); r0 = _b + 16u; } }
    if (C) { { u32 _b = r0; _cfg_wr32(_b + 0u, r2); _cfg_wr32(_b + 4u, r3); _cfg_wr32(_b + 8u, r12); _cfg_wr32(_b + 12u, lr); r0 = _b + 16u; } }
    if (C) { r1 = _cfg_sub_f(r1, 0x20u, N, Z, C, V); }
    if (C) { goto L_002c4b48; }
    r1 = (r1 << 28u); _cfg_logic_f(r1, N, Z);
    if (C) { { u32 _b = r0; _cfg_wr32(_b + 0u, r2); _cfg_wr32(_b + 4u, r3); _cfg_wr32(_b + 8u, r12); _cfg_wr32(_b + 12u, lr); r0 = _b + 16u; } }
    if (N) { { u32 _b = r0; _cfg_wr32(_b + 0u, r2); _cfg_wr32(_b + 4u, r3); r0 = _b + 8u; } }
    { u32 _b = sp;
    lr = _cfg_rd32(_b + 0u);
    sp = _b + 4u;
    }
    r1 = (r1 << 2u); _cfg_logic_f(r1, N, Z);
    if (C) { _cfg_wr32(r0, r2); r0 = (r0 + 0x4u); }
    if (Z) { return r0; }
    if (N) { _cfg_wr16(r0, r2); r0 = (r0 + 0x2u); }
    _cfg_logic_f((r1) & (0x40000000u), N, Z);
    if (!Z) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e0e28, 84)
extern "C" u32 __h18_lift_003e0e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0e28");
extern "C" u32 __h18_lift_003e0e28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd16((r0 - 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x2fu, N, Z, C, V); }
    if (Z) { goto L_003e0e74; }
    (void)_cfg_sub_f(r1, 0x2eu, N, Z, C, V);
    if (Z) { r2 = _cfg_rd16((r0 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003e0e74; }
    (void)_cfg_sub_f(r1, 0x2eu, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x2eu, N, Z, C, V); }
    if (!Z) { goto L_003e0e6c; }
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e0e74; }
L_003e0e6c:;
    r0 = 0x0u;
    return r0;
L_003e0e74:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140854, 88)
extern "C" u32 __h18_lift_00140854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140854");
extern "C" u32 __h18_lift_00140854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr16((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr16((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    r1 = (r0) + (0x18u);
    r12 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0x2cu), r2);
    _cfg_wr32((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0xb8u), r2);
    _cfg_wr16((r0 + 0xbcu), r2);
    _cfg_wr32((r0 + 0xc0u), r2);
    _cfg_wr16((r0 + 0xc4u), r2);
    _cfg_wr32((r0 + 0xc8u), r2);
    r3 = (r0) + (0xccu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0xe0u), r2);
    _cfg_wr32((r0 + 0xe4u), r2);
    _cfg_wr8((r0 + 0x18du), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001aa094, 88)
extern "C" u32 __h18_lift_001aa094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001aa094");
extern "C" u32 __h18_lift_001aa094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32((r0 + 0x18u));
    r12 = (r0) + (0x20u);
    r2 = 0x1u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32((r0 + 0xbcu));
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r4 + (r1 << 2u)));
    _cfg_wr8((r3 + r12), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001aa0ec, 88)
extern "C" u32 __h18_lift_001aa0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001aa0ec");
extern "C" u32 __h18_lift_001aa0ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32((r0 + 0x18u));
    r12 = (r0) + (0x20u);
    r2 = 0x0u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32((r0 + 0xbcu));
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r4 + (r1 << 2u)));
    _cfg_wr8((r3 + r12), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c1d2c, 88)
extern "C" u32 __h18_lift_001c1d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c1d2c");
extern "C" u32 __h18_lift_001c1d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x18u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r5 = 0x2u;
    r4 = _cfg_rd32((r0 + 0xbcu));
    r12 = (r0) + (0x20u);
    r1 = (r5) + ((r1 << 2u));
    r2 = 0x0u;
    r1 = _cfg_rd16((r4 + r1));
    _cfg_wr8((r3 + r12), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
    return r0;
}
