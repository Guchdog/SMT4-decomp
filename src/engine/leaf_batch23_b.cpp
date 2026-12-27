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

extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4



extern "C" u32 __h18_call_0022e4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e4e8"); // 0x0022e4e8
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_00297688(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297688
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_00291950(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291950
extern "C" u32 func_003dc244(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dc244
extern "C" u32 script_vm_func_00247084(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00247084
extern "C" u32 script_vm_func_0024c828(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c828
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Direct ARM BL targets are ledger symbols so supported R_ARM_CALL relocations can be resolved.
extern "C" void camp_func_0022e4e8();
extern "C" void script_vm_func_00287d74();
extern "C" void script_vm_func_002971e4();

// Bounded post-return literal words remain at their original PC-relative offsets.
// DECOMP_FUNC(0x002f61a4, 32)
extern "C" u32 __h18_lift_002f61a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f61a4");
extern "C" u32 __h18_lift_002f61a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fec24, 32)
extern "C" u32 script_vm_func_002fec24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0025bd48, 36)
extern "C" u32 ui_func_0025bd48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + (a1 << 0x5u));
    u32 t1 = (t0 + (a1 << 0x7u));
    u32 t2 = (0x4d9d88u + (t1 << 0x2u));
    u32 t3 = (t2 + (a0 << 0x2u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x264u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x8u)));
    return t5;
}

// DECOMP_FUNC(0x0026ada8, 36)
extern "C" u32 __h18_lift_0026ada8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ada8");
extern "C" u32 __h18_lift_0026ada8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x430u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027ceb8, 36)
extern "C" u32 script_vm_func_0027ceb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cd88u));
    *reinterpret_cast<u16*>((t0 + 0x8u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0xau)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0x4u)) = static_cast<u16>(a0);
    *reinterpret_cast<u16*>((t0 + 0x6u)) = static_cast<u16>(a1);
    return a0;
}

// DECOMP_FUNC(0x0027db00, 36)
extern "C" u32 __h18_lift_0027db00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db00");
extern "C" u32 __h18_lift_0027db00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a78u;
    r1 = 0x2u;
    r2 = 0xffu;
    r0 = _cfg_rd32(r0);
    r3 = (r0) + (0x30u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x38u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027de14, 36)
extern "C" u32 script_vm_func_0027de14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    *reinterpret_cast<u8*>((t0 + 0xfd8u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((t0 + 0xe96u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xe95u)) = static_cast<u8>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0028f914, 36)
extern "C" u32 __h18_lift_0028f914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f914");
extern "C" u32 __h18_lift_0028f914(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x400u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029111c, 36)
extern "C" u32 __h18_lift_0029111c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029111c");
extern "C" u32 __h18_lift_0029111c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002958bc, 36)
extern "C" u32 script_vm_func_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2dcu)));
    u32 t3 = (t2 == 0x3u) ? (0x1u) : (t2);
    u32 t4 = (t2 != 0x3u) ? (0x0u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002958e0, 36)
extern "C" u32 script_vm_func_002958e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2dcu)));
    u32 t3 = (t2 == 0x8u) ? (0x1u) : (t2);
    u32 t4 = (t2 != 0x8u) ? (0x0u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x0029e398, 36)
extern "C" u32 script_vm_func_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2dcu)));
    u32 t3 = (t2 == 0x1u) ? (0x0u) : (t2);
    u32 t4 = (t2 != 0x1u) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x0029e468, 36)
extern "C" u32 __h18_lift_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468");
extern "C" u32 __h18_lift_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd20u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x744u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a0f88, 36)
extern "C" u32 __h18_lift_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88");
extern "C" u32 __h18_lift_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a3068, 36)
extern "C" u32 battle_func_002a3068(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x1u));
    u32 t1 = (0x4dad80u + (t0 << 0x3u));
    *reinterpret_cast<u8*>((t1 + 0x4u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((t1 + 0x5u)) = static_cast<u8>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x002a89e4, 36)
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x7u));
    u32 t1 = (t0 + (a0 << 0x8u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t3 = (t2 + 0x8cu);
    u32 t4 = (t3 + (t1 << 0x2u));
    u32 t5 = (t4 + 0x90u);
    return t5;
}

// DECOMP_FUNC(0x002a8a8c, 36)
extern "C" __attribute__((minsize)) u32 ui_func_002a8a8c() {
    const u32 global_pointer = 0x0043DCB0u;
    const u32 manager =
        *reinterpret_cast<volatile const u32*>(global_pointer + 4u);
    u32 object = manager + 0x600u;
    // Keep the raw return base distinct from the signed-halfword access base.
    asm volatile("" : "+r"(object));
    const u32 counter_address = object + 0x4Cu;
    auto* const counter = reinterpret_cast<volatile s16*>(counter_address);
    const s16 value = *counter;
    if (value > 0) {
        *counter = static_cast<s16>(value - 1);
    }
    return object;
}

// DECOMP_FUNC(0x002b9008, 36)
extern "C" void camp_func_002b9008() {
    // The callback ignores its incoming r0; the global structure's +4 pointer
    // selects the manager whose separate signed counter lives at +0x64A.
    const u32 manager = *reinterpret_cast<volatile const u32*>(0x0043DCB4u);
    auto* const manager_base = reinterpret_cast<volatile u8*>(manager + 0x600u);
    auto* const counter = reinterpret_cast<volatile s16*>(manager_base + 0x4Au);
    const s16 value = *counter;
    if (value > 10) *counter = static_cast<s16>(value - 1);

}

// DECOMP_FUNC(0x002c2684, 36)
extern "C" u32 battle_func_002c2684(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4c6290u + 0x124u)));
    u32 t1 = (0x4c6290u + (t0 << 0x2u));
    *reinterpret_cast<u32*>((t1 + 0x134u)) = static_cast<u32>(a0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4c6290u + 0x124u)));
    u32 t3 = (0x4c6290u + (t2 << 0x2u));
    *reinterpret_cast<u32*>((t3 + 0x140u)) = static_cast<u32>(a1);
    return t3;
}

// DECOMP_FUNC(0x002c58cc, 36)
extern "C" u32 __h18_lift_002c58cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c58cc");
extern "C" u32 __h18_lift_002c58cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r2 = _cfg_rd32((r1 + 0x18u));
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    _cfg_wr32((r1 + 0x18u), r0);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    _cfg_wr8((r1 + 0x2u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e10a4, 36)
extern "C" u32 func_002e10a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + (a1 << 0x5u));
    u32 t1 = (t0 + (a1 << 0x7u));
    u32 t2 = (0x4d9880u + (t1 << 0x2u));
    u32 t3 = (t2 + (a0 << 0x2u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x264u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x8u)));
    return t5;
}

// DECOMP_FUNC(0x002e3118, 36)
extern "C" u32 func_002e3118(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0xb4u)));
    u32 t3 = (t2 == 0x0u) ? (0x1u) : (t2);
    u32 t4 = (t2 != 0x0u) ? (0x0u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002ed3e0, 36)
extern "C" u32 __h18_lift_002ed3e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ed3e0");
extern "C" u32 __h18_lift_002ed3e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002597cc, 40)
extern "C" u32 __h18_lift_002597cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002597cc");
extern "C" u32 __h18_lift_002597cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r2 = 0x24b27u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x88u);
    r1 = _cfg_rd8((r1 + r2));
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00276034, 40)
extern "C" u32 script_vm_func_00276034(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    *reinterpret_cast<u8*>((t0 + 0xf28u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((t0 + 0xf2bu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf2cu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf2du)) = static_cast<u8>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x00298fc4, 40)
extern "C" u32 camp_func_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1c00u);
    u32 t2 = (t1 + 0x268u);
    u32 t3 = (t0 + 0x1c00u);
    u32 t4 = (t3 + 0x26cu);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(a0);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(a1);
    return a0;
}

// DECOMP_FUNC(0x0029d8fc, 40)
extern "C" s32 ui_func_0029d8fc(s16 handle) {
    auto* const manager = *reinterpret_cast<void* volatile*>(0x0043DCB4u);
    auto* const bytes = static_cast<volatile u8*>(manager);
    const s16 active_panel = *reinterpret_cast<volatile s16*>(bytes + 0x64Eu);
    if (active_panel != handle) {
        return 0;
    }
    return bytes[0x08u];
}

// DECOMP_FUNC(0x0029e8c0, 40)
extern "C" u32 __h18_lift_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0");
extern "C" u32 __h18_lift_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x43e188u;
    r3 = 0x1u;
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr8((r2 + 0x81u), r1);
    _cfg_wr32((r2 + 0x70u), r0);
    _cfg_wr32((r2 + 0x74u), r0);
    r0 = r3;
    _cfg_wr8((r2 + 0x80u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029eb30, 40)
extern "C" u32 camp_func_0029eb30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    *reinterpret_cast<u8*>((t1 + 0x2efu)) = static_cast<u8>(a0);
    u32 t2 = (static_cast<s32>(a0) < static_cast<s32>(0x0u)) ? (0x0u) : (a0);
    if (static_cast<s32>(a0) < static_cast<s32>(0x0u)) { *reinterpret_cast<u8*>((t1 + 0x2f4u)) = static_cast<u8>(t2); }
    if (static_cast<s32>(a0) >= static_cast<s32>(0x0u)) { *reinterpret_cast<u8*>((t1 + 0x2f4u)) = static_cast<u8>(a1); }
    return t2;
}

// DECOMP_FUNC(0x002a0678, 40)
extern "C" u32 ui_func_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x2u));
    u32 t1 = (0x4d9758u + (t0 << 0x2u));
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(a1);
    *reinterpret_cast<u32*>((t1 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((t1 + 0x10u)) = static_cast<u8>(0x2u);
    return t1;
}

// DECOMP_FUNC(0x002db968, 40)
extern "C" u32 __h18_lift_002db968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002db968");
extern "C" u32 __h18_lift_002db968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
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
    r1 = 0x4ea81cu;
    r2 = (r1) + (0x180u);
    r1 = (r1) + (0x1a0u);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e0594, 40)
extern "C" u32 __h18_lift_002e0594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e0594");
extern "C" u32 __h18_lift_002e0594(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r3 = 0x1u;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = (r0) + (0x20u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr8((r0 + 0x9u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f98ec, 40)
extern "C" u32 func_002f98ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    u32 t1 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t1, 4);
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(t0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x4u)));
    *reinterpret_cast<u32*>((a0 + 0x24u)) = static_cast<u32>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x8u)));
    *reinterpret_cast<u32*>((a0 + 0x28u)) = static_cast<u32>(t3);
    *reinterpret_cast<f32*>((a0 + 0x2cu)) = f0;
    return a0;
}

// DECOMP_FUNC(0x002faf14, 40)
extern "C" u32 func_002faf14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    u32 t1 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t1, 4);
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(t0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x4u)));
    *reinterpret_cast<u32*>((a0 + 0x24u)) = static_cast<u32>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x8u)));
    *reinterpret_cast<u32*>((a0 + 0x28u)) = static_cast<u32>(t3);
    *reinterpret_cast<f32*>((a0 + 0x2cu)) = f0;
    return a0;
}

// DECOMP_FUNC(0x002fea30, 40)
extern "C" u32 func_002fea30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x5fu)) = static_cast<u8>(0x0u); }
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    if (t1 != 0x0u) { *reinterpret_cast<u8*>((t1 + 0x5fu)) = static_cast<u8>(0x0u); }
    return t1;
}

// DECOMP_FUNC(0x0027605c, 44)
extern "C" u32 script_vm_func_0027605c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    *reinterpret_cast<u8*>((t0 + 0xf60u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((t0 + 0xf63u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf64u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf65u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf99u)) = static_cast<u8>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0027e5fc, 44)
extern "C" u32 engine_func_0027e5fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x9u);
    *reinterpret_cast<u8*>((a0 + 0x2cu)) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t1 = (t0 + 0x2c00u);
    u32 t2 = (t1 + 0x398u);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(0x0u);
    return t2;
}

// DECOMP_FUNC(0x0029c660, 44)
extern "C" u32 __h18_lift_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660");
extern "C" u32 __h18_lift_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4d9758u;
    r0 = (r0) + ((r0 << 2u));
    r12 = 0x0u;
    r0 = (r3) + ((r0 << 2u));
    r3 = 0x1u;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r12);
    _cfg_wr8((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0xcu), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a49d0, 44)
extern "C" u32 func_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    u32 t1 = 0x40c80000u; f32 f1; __builtin_memcpy(&f1, &t1, 4);
    *reinterpret_cast<f32*>(a0) = f0;
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x1u);
    *reinterpret_cast<f32*>((a0 + 0x4u)) = f1;
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x002aed40, 44)
extern "C" u32 __h18_lift_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aed40");
extern "C" u32 __h18_lift_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x464a70u;
    r1 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r2 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (C && !Z) { r2 = (r0) + ((r0 << 1u)); }
    if (C && !Z) { r0 = (r2) + ((r0 << 3u)); }
    if (!C || Z) { r0 = 0x0u; }
    if (C && !Z) { r0 = (r1) + ((r0 << 2u)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c2ba4, 44)
extern "C" u32 __h18_lift_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2ba4");
extern "C" u32 __h18_lift_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4d9758u;
    r0 = (r0) + ((r0 << 2u));
    r12 = 0x0u;
    r0 = (r3) + ((r0 << 2u));
    r3 = 0x2u;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r12);
    _cfg_wr8((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0xcu), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d5618, 44)
extern "C" u32 __h18_lift_002d5618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d5618");
extern "C" u32 __h18_lift_002d5618(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x465278u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = 0x1u;
    _cfg_wr8((r12 + 0x10u), r4);
    _cfg_wr16((r12 + 0x2u), r0);
    _cfg_wr16((r12 + 0x6u), r1);
    _cfg_wr16((r12 + 0xau), r2);
    _cfg_wr16((r12 + 0xeu), r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fde90, 44)
extern "C" u32 func_002fde90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (a1 + (a1 << 0x2u));
    u32 t3 = (0x478000u + (t1 << 0x3u));
    u32 t4 = (0x6u + (t2 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x13cu)));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const s16*>((t5 + t4)));
    return t6;
}

// DECOMP_FUNC(0x002573ec, 48)
extern "C" u32 __h18_lift_002573ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002573ec");
extern "C" u32 __h18_lift_002573ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4ea7d4u;
    r3 = (r2) + (0x14u);
    r12 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + (r1 << 2u)), r0); }
    if (!Z) { r2 = _cfg_rd32((r3 + (r1 << 2u))); }
    if (!Z) { _cfg_wr32(r2, r0); }
    r2 = 0x0u;
    _cfg_wr32((r3 + (r1 << 2u)), r0);
    _cfg_wr32(r0, r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026e85c, 48)
extern "C" u32 __h18_lift_0026e85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026e85c");
extern "C" u32 __h18_lift_0026e85c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x43e2a8u;
    r2 = 0x24b27u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x88u);
    { u32 _a = (r1 + r2); u32 _wb = (r1 + r2); r2 = _cfg_rd8(_a); r1 = _wb; }
    if (!Z) { r0 = (r0) | (r2); }
    if (Z) { r0 = (r2) & ~(r0); }
    _cfg_wr8(r1, r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273610, 48)
extern "C" u32 __h18_lift_00273610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273610");
extern "C" u32 __h18_lift_00273610(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e278u;
    r3 = 0x1u;
    r2 = 0x0u;
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xf9au), r3);
    _cfg_wr8((r1 + 0xf9cu), r2);
    _cfg_wr8((r1 + 0xf9du), r2);
    _cfg_wr8((r1 + 0xf9eu), r2);
    _cfg_wr32((r1 + 0xfd0u), r2);
    r1 = (r1 + 0xfd0u);
    _cfg_wr32((r1 + 0x4u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287990, 48)
extern "C" u32 script_vm_func_00287990(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x2u));
    u32 t1 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t1, 4);
    u32 t2 = (0x4d9758u + (t0 << 0x2u));
    *reinterpret_cast<u32*>((t2 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t2 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((t2 + 0x10u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<f32*>(t2) = f0;
    return t2;
}

// DECOMP_FUNC(0x0029c6dc, 48)
extern "C" u32 __h18_lift_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc");
extern "C" u32 __h18_lift_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x43e188u;
    r12 = 0x3u;
    r3 = 0x0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr8((r2 + 0x7cu), r12);
    _cfg_wr32((r2 + 0x70u), r0);
    _cfg_wr32((r2 + 0x74u), r0);
    _cfg_wr8((r2 + 0x81u), r1);
    r0 = 0x1u;
    _cfg_wr32((r2 + 0x64u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cf2d8, 48)
extern "C" u32 __h18_lift_002cf2d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cf2d8");
extern "C" u32 __h18_lift_002cf2d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd20u;
    r1 = 0x0u;
    r2 = 0x2u;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8((r0 + 0x74cu), r1);
    _cfg_wr32((r0 + 0x744u), r2);
    r2 = _cfg_rd8((r0 + 0x74du));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    _cfg_wr8((r0 + 0x74du), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00259510, 52)
extern "C" u32 __h18_lift_00259510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00259510");
extern "C" u32 __h18_lift_00259510(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44de98u;
    r1 = _cfg_rd32((r1 + 0x20u));
    r2 = _cfg_rd32((r1 + 0x1cu));
    r0 = (r2) - (r0);
    r0 = (r0) - (0x1u);
    r2 = (r1) + (r0);
    r2 = _cfg_rd8((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (Z) { r0 = (r1) + ((r0 << 2u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = _cfg_rd32((r0 + 0x3cu)); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00276088, 52)
extern "C" u32 __h18_lift_00276088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276088");
extern "C" u32 __h18_lift_00276088(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447600u;
    r2 = 0x4u;
    r3 = 0x49fa1cu;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r3) - (0x100u);
    _cfg_wr16((r3 + 0x94u), r1);
    _cfg_wr8((r0 + 0x199u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282e6c, 52)
extern "C" u32 script_vm_func_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x2u));
    u32 t1 = (0x4d9758u + (t0 << 0x2u));
    *reinterpret_cast<u32*>((t1 + 0xcu)) = static_cast<u32>(a1);
    u32 t2 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    *reinterpret_cast<u32*>((t1 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((t1 + 0x10u)) = static_cast<u8>(0x3u);
    *reinterpret_cast<f32*>(t1) = f0;
    return t1;
}

// DECOMP_FUNC(0x00289010, 52)
extern "C" u32 __h18_lift_00289010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00289010");
extern "C" u32 __h18_lift_00289010(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x28f5c29u;
    r1 = (((r1 << 12u)) >= 32u ? 0u : ((r1) << (((r1 << 12u)) & 31u)));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r1))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (r1) - (_cfg_asr32(r1, 31u));
    r1 = (r1) + ((r1 << 2u));
    r1 = (((r1 << 2u)) >= 32u ? 0u : ((r1) << (((r1 << 2u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x1000u, N, Z, C, V);
    if (!C) { r1 = 0x1000u; }
    (void)_cfg_sub_f(r1, (r0 << 12u), N, Z, C, V);
    if (C) { r0 = 0x1u; }
    if (!C) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029c538, 52)
extern "C" u32 camp_func_0029c538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd90u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1eu)));
    u32 t2 = (t0 + (t1 << 0x1u));
    *reinterpret_cast<u16*>((t2 + 0xeu)) = static_cast<u16>(a0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1eu)));
    u32 t4 = (t0 + (t3 << 0x1u));
    *reinterpret_cast<u16*>((t4 + 0x16u)) = static_cast<u16>(a1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1eu)));
    u32 t6 = (t5 + 0x1u);
    *reinterpret_cast<u16*>((t0 + 0x1eu)) = static_cast<u16>(t6);
    return t6;
}

// DECOMP_FUNC(0x00286834, 56)
extern "C" u32 __h18_lift_00286834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286834");
extern "C" u32 __h18_lift_00286834(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[2] = 0x437f0000u;
    s[1] = 0x3f000000u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = 0x1u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    if (Z) { r1 = 0x0u; }
    r1 = (r1) | ((r0 << 4u));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[0];
    r0 = (r0) & (0xffu);
    r0 = (r1) | ((r0 << 8u));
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

// DECOMP_FUNC(0x002b3b34, 56)
extern "C" u32 __h18_lift_002b3b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b3b34");
extern "C" u32 __h18_lift_002b3b34(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) & (0xffu);
    s[0] = r1;
    s[1] = 0x3b800000u;
    r1 = 0x407fc0u;
    r0 = (r0 >> 8u);
    r0 = (r1) + ((r0 << 4u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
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

// DECOMP_FUNC(0x002c0bcc, 56)
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x1u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4651c0u));
    u32 t2 = (t1 * 0x41c64e6du);
    u32 t3 = (t2 + 0x3000u);
    u32 t4 = (t3 + 0x39u);
    *reinterpret_cast<u32*>(0x4651c0u) = static_cast<u32>(t4);
    u32 t5 = (t4 >> 0x10u);
    u32 t6 = (t5 * t0);
    u32 t7 = (t6 >> 0x10u);
    return t7;
}

// DECOMP_FUNC(0x002d3ddc, 56)
extern "C" u32 __h18_lift_002d3ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d3ddc");
extern "C" u32 __h18_lift_002d3ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447e10u;
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    r12 = 0xau;
    r2 = _cfg_rd32(r2);
    _cfg_wr16((r2 + 0xcu), r0);
    _cfg_wr16((r2 + 0xeu), r1);
    _cfg_wr32((r2 + 0x4u), r3);
    _cfg_wr32((r2 + 0x8u), r3);
    if (!Z) { r0 = 0x63u; }
    _cfg_wr32(r2, r12);
    if (!Z) { _cfg_wr32(r2, r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8174, 56)
extern "C" u32 __h18_lift_002d8174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d8174");
extern "C" u32 __h18_lift_002d8174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44ea80u;
    r1 = 0x44fca8u;
    r2 = 0x0u;
    r3 = 0x1u;
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr32((r0 + 0x58u), r2);
    { u32 _a = (r0 + 0x50u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r1 + 0xcu), r3);
    r0 = _cfg_rd32((r1 + 0x10u));
    r0 = (r0) | (0x10u);
    _cfg_wr32((r1 + 0x10u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029a3c4, 60)
extern "C" u32 script_vm_func_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x7u) ? (0x1u) : (a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t3 = (a0 != 0x7u) ? (0x0u) : (t0);
    u32 t4 = (t1 + 0x1000u);
    u32 t5 = (t2 + 0x1e00u);
    u32 t6 = (t5 + 0x67u);
    u32 t7 = (a0 == 0x7u) ? (0x3u) : (a0);
    *reinterpret_cast<u8*>((t4 + 0x2f3u)) = static_cast<u8>(t3);
    *reinterpret_cast<u8*>(t6) = static_cast<u8>(t7);
    return t7;
}

// DECOMP_FUNC(0x002b7b34, 60)
extern "C" u32 __h18_lift_002b7b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b34");
extern "C" u32 __h18_lift_002b7b34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r1 + 0x10u));
    s[2] = _cfg_rd32((r1 + 0x20u));
    s[3] = 0x0u;
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[5] = _cfg_rd32((r1 + 0x14u));
    s[6] = _cfg_rd32((r1 + 0x24u));
    s[7] = 0x0u;
    s[8] = _cfg_rd32((r1 + 0x8u));
    s[9] = _cfg_rd32((r1 + 0x18u));
    s[10] = _cfg_rd32((r1 + 0x28u));
    s[11] = 0x0u;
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

// DECOMP_FUNC(0x0027dc18, 64)
extern "C" u32 __h18_lift_0027dc18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc18");
extern "C" u32 __h18_lift_0027dc18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4651c0u;
    r1 = 0x41c64e6du;
    s[1] = 0x37800080u;
    r2 = _cfg_rd32(r0);
    r1 = (r2) * (r1);
    r1 = (r1) + (0x3000u);
    r1 = (r1) + (0x39u);
    _cfg_wr32(r0, r1);
    r0 = (r1 >> 16u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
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

// DECOMP_FUNC(0x002735c8, 72)
extern "C" u32 __h18_lift_002735c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002735c8");
extern "C" u32 __h18_lift_002735c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4474f0u;
    r2 = 0x0u;
    r3 = 0xau;
    s[0] = 0x0u;
    r1 = _cfg_rd32((r1 + 0x4u));
    s[1] = 0x3f800000u;
    _cfg_wr32((r1 + 0x208u), r0);
    _cfg_wr8((r1 + 0xb0u), r2);
    _cfg_wr8((r1 + 0xb1u), r2);
    _cfg_wr16((r1 + 0xb2u), r3);
    _cfg_wr16((r1 + 0xb4u), r2);
    _cfg_wr32((r1 + 0xb8u), s[0]);
    r1 = (r1) + (0xbcu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dffd8, 72)
extern "C" u32 __h18_lift_002dffd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dffd8");
extern "C" u32 __h18_lift_002dffd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e40u;
    r1 = 0x2840u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + r0));
    r2 = (r1) + ((r1 << 5u));
    r1 = (r2) + ((r1 << 7u));
    r2 = 0x0u;
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x280u));
    r1 = (r1) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 3u));
    _cfg_wr32(r1, r2);
    r1 = (r1 + 0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = _cfg_rd32((r0 + 0x280u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x280u), r1);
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

// DECOMP_FUNC(0x002f4fbc, 72)
extern "C" u32 __h18_lift_002f4fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f4fbc");
extern "C" u32 __h18_lift_002f4fbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r3 = 0x43e2a8u;
    r2 = 0x98967fu;
    r1 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r3 + 0x4u));
    r1 = (r1) + (0x24800u);
    r1 = (r1) + (0x3a8u);
    r12 = (r3) + (0x88u);
    r3 = _cfg_rd32(r1);
    r1 = (r12) + (0x24000u);
    r1 = (r1) + (0xb20u);
    r0 = (r0) + (r3);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C && !Z) { _cfg_wr32(r1, r2); }
    if (!C || Z) { _cfg_wr32(r1, r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bf710, 76)
extern "C" u32 __h18_lift_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710");
extern "C" u32 __h18_lift_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = s[0];
    s[1] = 0x0u;
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f800000u; }
    r0 = 0x4d4680u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
    _cfg_wr32((r0 + 0x84u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x48u), s[0]);
    _cfg_wr32((r0 + 0x58u), s[0]);
    _cfg_wr32((r0 + 0x68u), s[0]);
    _cfg_wr8((r0 + 0x7du), r1);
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

// DECOMP_FUNC(0x00256c3c, 84)
extern "C" u32 engine_func_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    u32 t1 = 0x0u; f32 f1; __builtin_memcpy(&f1, &t1, 4);
    *reinterpret_cast<f32*>((a0 + 0x3cu)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x28u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x14u)) = f0;
    *reinterpret_cast<f32*>(a0) = f0;
    *reinterpret_cast<f32*>((a0 + 0xcu)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x1cu)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x2cu)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x10u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x8u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x4u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x24u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x20u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x18u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x38u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x34u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x30u)) = f1;
    return a0;
}

// DECOMP_FUNC(0x0024ba44, 88)
extern "C" u32 __h18_lift_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ba44");
extern "C" u32 __h18_lift_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4d9748u; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    s[1] = 0x33800000u;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r4 = (r12 << 1u);
    r12 = (r2 << 2u);
    r4 = (r4) | ((r3 >> 31u));
    r2 = (r12) | ((r1 >> 30u));
    r1 = (r2) ^ (r4);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0xcu);
    _cfg_wr32(r0, r3);
    r0 = (r1) & ~(0xff000000u);
    s[0] = r0;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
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

// DECOMP_FUNC(0x0026e8a0, 92)
extern "C" u32 __h18_lift_0026e8a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0026e8a0");
extern "C" u32 __h18_lift_0026e8a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r3 = 0x270fu;
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = (r2) + (0x9800u);
    r1 = (r1) + (0x6cu);
    r2 = (r2) + (0x9000u);
    r12 = _cfg_rd32(r1);
    r2 = (r2) + (0x870u);
    r12 = (r12) + (r0);
    _cfg_wr32(r1, r12);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (r0);
    r0 = 0x43e2a8u;
    _cfg_wr32(r2, r1);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C || Z) { r3 = r1; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x9000u);
    r0 = (r0) + (0x870u);
    _cfg_wr32(r0, r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bef14, 92)
extern "C" u32 __h18_lift_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14");
extern "C" u32 __h18_lift_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4d4680u;
    s[0] = 0x3f800000u;
    r2 = _cfg_rd32((r0 + 0x84u));
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x38u), r2);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x40u), s[0]);
    _cfg_wr32((r0 + 0x44u), s[0]);
    _cfg_wr32((r0 + 0x48u), r2);
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    _cfg_wr32((r0 + 0x54u), s[0]);
    _cfg_wr32((r0 + 0x58u), r2);
    r0 = (r0 + 0x58u);
    r0 = (r0) + (0x4u);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00246d94, 100)
extern "C" u32 __h18_lift_00246d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246d94");
extern "C" u32 __h18_lift_00246d94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4ea91cu;
    s[0] = 0x437f0000u;
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    r1 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r3 = (r1) & (0xffu);
    r0 = (((r0 << 24u)) >= 32u ? 0u : ((r0) << (((r0 << 24u)) & 31u)));
    r0 = (r0) | ((r3 << 16u));
    r2 = s[1];
    r1 = s[0];
    r2 = (r2) & (0xffu);
    r1 = (r1) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r0 = (r0) | (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00246df8, 100)
extern "C" u32 __h18_lift_00246df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246df8");
extern "C" u32 __h18_lift_00246df8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0 << 8u);
    r3 = (r0 << 16u);
    r2 = (r1 >> 24u);
    r1 = (r0 >> 24u);
    r3 = (r3 >> 24u);
    r12 = (r0) & (0xffu);
    s[4] = r1;
    s[2] = r2;
    s[3] = r3;
    s[1] = r12;
    s[0] = 0x3b808081u;
    r0 = 0x4ea91cu;
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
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

// DECOMP_FUNC(0x00257614, 100)
extern "C" u32 __h18_lift_00257614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257614");
extern "C" u32 __h18_lift_00257614(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0 << 8u);
    r3 = (r0 << 16u);
    r2 = (r1 >> 24u);
    r1 = (r0 >> 24u);
    r3 = (r3 >> 24u);
    r12 = (r0) & (0xffu);
    s[4] = r1;
    s[2] = r2;
    s[3] = r3;
    s[1] = r12;
    s[0] = 0x3b808081u;
    r0 = 0x4ea91cu;
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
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

// DECOMP_FUNC(0x0024603c, 120)
extern "C" u32 __h18_lift_0024603c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024603c");
extern "C" u32 __h18_lift_0024603c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4ea81cu;
    r1 = (r0) + (0x100u);
    r0 = (r0) + (0x140u);
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r0 + 0x8u));
    s[14] = _cfg_rd32((r0 + 0xcu));
    r2 = (r0) + (0x10u);
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (0x20u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[14]));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    s[13] = _cfg_rd32(_b + 12u);
    }
    s[4] = _cfg_rd32((r1 + 0x8u));
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    s[9] = _cfg_rd32(_b + 12u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[7])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[9])));
    _cfg_wr32((r1 + 0x8u), s[5]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024511c, 124)
extern "C" u32 __h18_lift_0024511c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0024511c");
extern "C" u32 __h18_lift_0024511c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    r4 = 0x4u;
    r0 = (r0) + ((r1 << 2u));
    r6 = 0x4a24u;
    r12 = _cfg_rd32((sp + 0x18u));
    r5 = 0x0u;
    r7 = (r6) | ((r4 << 1u));
    r8 = (r7) + ((r4 << 1u));
    _cfg_wr32((r6 + r0), r4);
    _cfg_wr32((r7 + r0), r5);
    r1 = 0x439a3cu;
    r9 = (r8) | ((r4 << 1u));
    _cfg_wr32((r8 + r0), r3);
    r3 = (r7) & ~((r4 << 3u));
    _cfg_wr32((r9 + r0), r2);
    r1 = (r1) + ((r2 << 2u));
    r3 = _cfg_rd32((r3 + r0));
    r2 = (r0) + (0x4800u);
    r2 = (r2) + (0x214u);
    r0 = (r0) + (0x4800u);
    _cfg_wr32(r2, r3);
    r1 = _cfg_rd32(r1);
    r0 = (r0) + (0x21cu);
    r1 = _cfg_rev32(r1);
    r1 = (r1) & ~(0xffu);
    r1 = (r1) | (r12);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a2ea0, 124)
extern "C" u32 __h18_lift_002a2ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2ea0");
extern "C" u32 __h18_lift_002a2ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4ea81cu;
    r1 = (r0) + (0x110u);
    r2 = (r0) + (0x100u);
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x100u);
    s[11] = _cfg_rd32((r0 + 0x108u));
    s[9] = _cfg_rd32((r0 + 0x118u));
    s[8] = _cfg_rd32((r0 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[2]));
    { u32 _b = r2;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_rd32((r0 + 0x11cu));
    r0 = (r0) + (0x108u);
    s[5] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[6]) * _cfg_f32(s[9])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[7]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[11]) * _cfg_f32(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[8])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[11]) * _cfg_f32(s[9])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[8])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[9]) * _cfg_f32(s[8])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[10])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[11]) * _cfg_f32(s[10])));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023ebf0, 28)
extern "C" u32 camp_func_0023ebf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_00297688(a0, a1, a2, a3);
    u32 t1 = (t0 + (t0 << 0x3u));
    u32 t2 = (0x439ae8u + (t1 << 0x2u));
    return t2;
}

// DECOMP_FUNC(0x00262648, 28)
extern "C" u32 script_vm_func_00262648(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x72u)));
    u32 t2 = (t1 & ~(a0));
    *reinterpret_cast<u16*>((t0 + 0x72u)) = static_cast<u16>(t2);
    return t0;
}

// DECOMP_FUNC(0x002fff04, 28)
extern "C" u32 func_002fff04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t1 = func_003dc244(t0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0021ebe0, 32)
extern "C" u32 ui_func_0021ebe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x434388u + 0x8u)));
    u32 t2 = (t1 != 0x0u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002543d8, 32)
extern "C" u32 script_vm_func_002543d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x200u)));
    u32 t3 = (t2 & ~(0x60u));
    *reinterpret_cast<u8*>((t1 + 0x200u)) = static_cast<u8>(t3);
    return t1;
}

// DECOMP_FUNC(0x00258020, 32)
extern "C" u32 __h18_lift_00258020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00258020");
extern "C" u32 __h18_lift_00258020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = sp;
    r0 = __h18_call_0022e4e8(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r0 = (r0) & ~(0xfc00u);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027f150, 32)
extern "C" u32 __h18_lift_0027f150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f150");
extern "C" u32 __h18_lift_0027f150(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd824, 32)
extern "C" u32 func_002cd824(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433a58u));
    u32 t1 = func_00291950(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x433a58u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002e3664, 32)
extern "C" u32 engine_func_002e3664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43ded0u));
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x43ded0u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002efec8, 32)
extern "C" u32 engine_func_002efec8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>((0x432ce0u + 0x4u)) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7664, 32)
extern "C" u32 script_vm_func_002f7664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t1 = script_vm_func_00247084(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002f7928, 32)
extern "C" u32 battle_func_002f7928(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439b58u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x30u)));
    u32 t2 = battle_func_0028df54(t1, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x00224d24, 36)
extern "C" u32 func_00224d24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x1u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002cfb80, 36)
extern "C" u32 func_002cfb80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x2u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbee0, 36)
extern "C" u32 func_002dbee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0xfu, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbf04, 36)
extern "C" u32 func_002dbf04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x10u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3efc, 36)
extern "C" u32 func_002e3efc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0xbu, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3f20, 36)
extern "C" u32 func_002e3f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x4u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3f44, 36)
extern "C" u32 func_002e3f44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x3u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3f68, 36)
extern "C" u32 func_002e3f68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x6u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3f8c, 36)
extern "C" u32 func_002e3f8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0x5u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002ffe4c, 36)
extern "C" u32 func_002ffe4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0024c828(t0, 0xcu, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x00210be4, 40)
extern "C" u32 __h18_lift_00210be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00210be4");
extern "C" u32 __h18_lift_00210be4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x43da28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x560u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287ab4, 40)
extern "C" u32 engine_func_00287ab4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x202u)));
    u32 t3 = (t2 & ~(0x2u));
    u32 t4 = (t3 | (a1 << 0x1u));
    *reinterpret_cast<u8*>((t1 + 0x202u)) = static_cast<u8>(t4);
    return t1;
}
