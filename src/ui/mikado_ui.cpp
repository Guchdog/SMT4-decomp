#include "ui/mikado_ui.h"
#include "ui/status_down.h"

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


namespace smt4::ui {

// Readable prefix only. The entry passes its incoming r0 to 0x00262a44 and
// returns if that call yields null; the long sprite-draw path is still
// unresolved. In particular, the old +0.25f scroll update was not supported
// by the binary access pattern and is intentionally not retained as fact.
[[maybe_unused]] static void Ui_MikadoCastleScene_DecompiledPrefix(
    MikadoCastleWork* work, void* scene_ctx) {
    (void)scene_ctx;
    using ContextResolver = void* (*)(void*);
    auto resolve_context = reinterpret_cast<ContextResolver>(0x00262a44);
    if (resolve_context(work) == nullptr) {
        return;
    }
}

// Exact ARM-state body; the final inline data pool is 0x001f0424..0x001f0430,
// after which the return path resumes at 0x001f0434. The final epilogue is
// at 0x001f0450.
extern "C" u32 __h18_call_00262a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262a44"); // 0x00262a44
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_00258308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00258308"); // 0x00258308
extern "C" u32 __h18_call_0029e990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e990"); // 0x0029e990
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
// DECOMP_FUNC(0x001eeea0, 5556)
extern "C" u32 __h18_lift_001eeea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_MikadoCastleScene");
extern "C" u32 __h18_lift_001eeea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xa8u);
    r0 = __h18_call_00262a44(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    if (Z) { goto L_001f0444; }
    r4 = _cfg_rd32((sp + 0xb4u));
    r6 = _cfg_rd32((sp + 0xb0u));
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r6;
    r2 = 0x3u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r5 = 0x6au;
    r3 = r6;
    r2 = (r5) + (0xa4u);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = (r5) + (0xa5u);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x110u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = (r5) + (0xa7u);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x4fu;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r10) + (0x6c00u);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd16((r0 + 0xe2u));
    r0 = (r10) + ((r0 << 3u));
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x390u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x4du;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = (~(0x0u));
    r8 = r0;
    r9 = r7;
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x3u));
    r11 = 0x5a5a5affu;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { r9 = 0xdc0f14ffu; }
    if (C && !Z) { r7 = r11; }
    if (C && !Z) { goto L_001eefe4; }
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = r11; }
    if (!Z) { goto L_001eefe4; }
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x72e027ffu; }
L_001eefe4:;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1eeff8u) + (0x3d4u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r8 + 0x8u));
    s[16] = 0x0u;
    r0 = (r0) + (r4);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[17] = 0x3f800000u;
    s[3] = s[16];
    s[2] = s[16];
    s[4] = s[17];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x68u);
    r1 = r7;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x4eu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r5);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1ef068u) + (0x364u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r1 = _cfg_rd16s((r7 + 0x8u));
    s[4] = s[17];
    r0 = (r0) + (r4);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[3] = s[16];
    s[2] = s[16];
    r1 = 0xf49800ffu;
    r2 = (sp) + (0x68u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x51u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r3 = _cfg_rd8((r5 + 0x3u));
    r1 = 0x6fu;
    r2 = (0x1ef0d0u) + (0x30cu);
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = 0x1u;
    r2 = (r1) + (r4);
    r1 = (r0) + (r6);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ef228; }
    r0 = _cfg_rd32((r10 + 0x3fcu));
    r7 = 0x79u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r1 >> 30u));
    r1 = 0x55555556u;
    r0 = _cfg_asr32(r0, 2u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = (r7) + (0x170u);
    r1 = (r1) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r6);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r10) + (0x24u);
    /* nop/hint */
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
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001ef1b4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_001ef1b4:;
    r2 = 0x1eau;
    r3 = r6;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r1);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_001ef220; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001ef220:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001ef228:;
    r0 = (r10) + (0x6c00u);
    r0 = (r0) + (0x7cu);
    r4 = r0;
    _cfg_wr32((sp + 0x64u), r0);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r7 = 0x0u;
    r0 = r4;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001ef8d0; }
L_001ef258:;
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = (r7) + (0x100u);
    r1 = (r1) + (0x25u);
    r0 = (r0) + (r7);
    r0 = (r10) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r6 = _cfg_rd16((r0 + 0xe2u));
    r0 = 0x24u;
    { u32 _a = (sp + 0xb0u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r4 = (r4) + (r1);
    r5 = (r5) + (r0);
    r0 = (r10) + ((r6 << 3u));
    r11 = (r0) + (0x1000u);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r11 + 0x390u));
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x11au;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x6au;
    r2 = (r1) + (0xa9u);
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0x6fu;
    r2 = 0x114u;
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x118u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1ef334u) + (0x98u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r9 + 0xcu));
    r2 = _cfg_rd16s((r6 + 0xau));
    r3 = _cfg_rd16s((r9 + 0xau));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = _cfg_rd16s(r1);
    r2 = (r2) + (r3);
    r2 = (r2) + (r5);
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r6 + 0x8u));
    r0 = (r0) + ((r0 >> 31u));
    s[0] = r2;
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    r1 = (r1) + (r12);
    r0 = (r0) + (r1);
    s[2] = r0;
    s[4] = s[17];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[16];
    r2 = (sp) + (0x68u);
    r1 = 0xffu;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    r0 = 0x1u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x119u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd16(r8);
    r1 = 0x0u;
    goto L_001ef3f4;
L_001ef3f4:;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1ef404u) - (0x38u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r9 + 0xcu));
    r2 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[4] = s[17];
    s[3] = s[16];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[2] = s[16];
    r1 = (r1) + (r2);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r5);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    r1 = 0x7a4c00ffu;
    r2 = (sp) + (0x68u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x117u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r11 + 0x390u));
    r9 = r0;
    r0 = 0x3u;
    (void)_cfg_sub_f(r0, (r1 >> 30u), N, Z, C, V);
    r0 = _cfg_rd16(r8);
    if (!Z) { goto L_001ef4ac; }
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x30u));
    /* nop/hint */
    goto L_001ef4b8;
L_001ef4ac:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x48u));
L_001ef4b8:;
    _cfg_wr32(sp, r0);
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp);
    r2 = (0x1ef4d0u) - (0xf4u);
    r1 = 0x79u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = (r0) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0x115u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r5);
    r2 = (r3) + (r12);
    r12 = (r2) + (r4);
    r2 = r1;
    r0 = _cfg_rd16s(r8);
    r3 = 0x79u;
    r1 = r12;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r12 = _cfg_rd16(r8);
    r1 = (r2) + (r3);
    r2 = (r0) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x7eu;
    r0 = r12;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x11bu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x6au;
    r2 = (r1) + (0xa9u);
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0x6fu;
    r2 = 0x114u;
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x118u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1ef61cu) - (0x250u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r9 + 0xcu));
    r2 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[4] = s[17];
    s[3] = s[16];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[2] = s[16];
    r1 = (r1) + (r2);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r5);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    r2 = (sp) + (0x68u);
    r1 = 0xffu;
    r0 = 0x1u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x119u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd16(r8);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1ef6b4u) - (0x2e8u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r9 + 0xcu));
    r2 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[4] = s[17];
    s[3] = s[16];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[2] = s[16];
    r1 = (r1) + (r2);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r5);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    r1 = 0x7a4c00ffu;
    r2 = (sp) + (0x68u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x117u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = (r11) + (0x390u);
    r9 = r0;
    { u32 _b = r11;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x3u;
    r1 = (r1 << 30u);
    r0 = (r1) | ((r0 >> 2u));
    (void)_cfg_sub_f(r2, (r0 >> 30u), N, Z, C, V);
    r0 = _cfg_rd16(r8);
    if (!Z) { goto L_001ef764; }
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    r11 = _cfg_rd16((sp + 0x30u));
    goto L_001ef770;
L_001ef764:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r11 = _cfg_rd8((r0 + 0x48u));
L_001ef770:;
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = 0x2u;
    r2 = 0x79u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x8u);
    r1 = (0x1ef790u) - (0x3b4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = (r0) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0x115u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r5);
    r3 = (r3) + (r12);
    r1 = (r3) + (r4);
    r0 = _cfg_rd16s(r8);
    r3 = 0x6fu;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r12 = _cfg_rd16s((r6 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r5);
    r3 = (r3) + (r12);
    r1 = (r3) + (r4);
    r0 = _cfg_rd16(r8);
    r3 = 0x74u;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
    r1 = 0x123u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    r0 = __h18_call_0029e990(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (N == V) { r0 = 0xffu; }
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = 0x8u;
    r3 = (sp) + (0x4u);
    r0 = 0x79u;
    r2 = (0x1ef88cu) + (0x3d0u);
    _cfg_wr32(sp, r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r8);
    }
    r3 = 0x1u;
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r0) + (r5);
    r1 = (r1) + (r4);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x64u));
    r7 = (r7) + (0x1u);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001ef258; }
L_001ef8d0:;
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xb8u));
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f03c0; }
    r0 = (r10) + ((r0 << 1u));
    r0 = (r0) + (0x6c00u);
    r1 = (sp) + (0xb0u);
    r9 = _cfg_rd16((r0 + 0xe2u));
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0x100u);
    r1 = (r1) + (0x46u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r10) + (0x24u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r7 = 0x79u;
    r2 = (r7) + (0xb1u);
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = (r7) + (0xb2u);
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x12cu;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r7 = 0x7eu;
    r2 = (r7) + (0xafu);
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x64u));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r10) + ((r0 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r0 + 0x38u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = _cfg_rd16s((r4 + 0xau));
    r8 = (r7) + (0xb1u);
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r5);
    if (Z) { goto L_001efd58; }
    r2 = r8;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001efa30:;
    r1 = r8;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r8 = r0;
    r0 = 0x3u;
    r1 = _cfg_rd32(r11);
    r7 = (r1) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001efa84; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_001efa84:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r8 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0xau));
    r12 = _cfg_rd16s((r8 + 0xau));
    r8 = _cfg_rd16s((r8 + 0x8u));
    r7 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r12);
    r12 = (r7) + (r8);
    r1 = (r0) + (r6);
    r0 = (r12) + (r5);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r10) + (0xb0u);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r6);
    r7 = (r0) + (r1);
    r0 = (r10) + (0xb0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = (r0) + (r5);
    r0 = 0x83u;
    r3 = (r2) + (r1);
    r2 = (r0) + (0xaeu);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r7 = (r1) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001efb48; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_001efb48:;
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r4 + 0xau));
    r4 = (r1) + (r5);
    r5 = (r0) + (r6);
    r0 = (r10) + ((r9 << 3u));
    r11 = (r0) + (0x1000u);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((r11 + 0x390u));
    r0 = (r0 << 17u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x13bu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x83u;
    r2 = (r1) + (0xb0u);
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0x88u;
    r2 = (r1) + (0xadu);
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x139u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r9 = (~(0x0u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r9 = 0x72e027ffu; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1efc10u) + (0x58u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r5);
    r1 = (r2) + (r3);
    r1 = (r1) + (r4);
    s[1] = r0;
    s[0] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    goto L_001efc6c;
L_001efc6c:;
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    r2 = (sp) + (0x68u);
    r1 = r9;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x13au;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r8);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1efcb0u) - (0x48u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0xcu));
    r2 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r7 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[4] = s[17];
    s[3] = s[16];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[2] = s[16];
    r1 = (r1) + (r2);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r5);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    r1 = 0xf49800ffu;
    r2 = (sp) + (0x68u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x138u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r11 + 0x390u));
    r7 = r0;
    r0 = 0x3u;
    (void)_cfg_sub_f(r0, (r1 >> 30u), N, Z, C, V);
    r0 = _cfg_rd16(r8);
    if (!Z) { goto L_001efd74; }
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x30u));
    /* nop/hint */
    goto L_001efd80;
L_001efd58:;
    r2 = 0x130u;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001efa30;
L_001efd74:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x48u));
L_001efd80:;
    r2 = 0x8du;
    r1 = 0x2u;
    r3 = (0x1efd90u) - (0x134u);
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = (r0) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = 0x136u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r12 = _cfg_rd16s(r8);
    r1 = (r2) + (r3);
    r2 = (r0) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x8du;
    r0 = r12;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001eff48; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r9 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001efe68; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_001efe68:;
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r9 = 0x97u;
    r2 = 0x58u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r4);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r10) + (0x13cu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x59u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r4);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r9 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001eff48; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_001eff48:;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r7 + 0x8u));
    r2 = (r2) + (r1);
    r0 = _cfg_rd16(r8);
    r1 = (r3) + (r12);
    r2 = (r2) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x9cu;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x390u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x13cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x6au;
    r2 = 0x134u;
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0x6fu;
    r2 = (r1) + (0xc6u);
    r0 = (r0) + (r5);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x139u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r7 = (~(0x0u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r7 = 0x72e027ffu; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1f0020u) - (0x3b8u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r5);
    r1 = (r2) + (r3);
    r1 = (r1) + (r4);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    r2 = (sp) + (0x68u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = r7;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x13au;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r8);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1f0098u) + (0x394u);
    r0 = (sp) + (0x68u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0xcu));
    r2 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r7 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[4] = s[17];
    s[3] = s[16];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[2] = s[16];
    r1 = (r1) + (r2);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r5);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    r1 = 0xf49800ffu;
    r2 = (sp) + (0x68u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x138u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = (r11) + (0x390u);
    r7 = r0;
    { u32 _b = r11;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x3u;
    r1 = (r1 << 30u);
    r0 = (r1) | ((r0 >> 2u));
    (void)_cfg_sub_f(r2, (r0 >> 30u), N, Z, C, V);
    r0 = _cfg_rd16(r8);
    if (!Z) { goto L_001f014c; }
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x30u));
    /* nop/hint */
    goto L_001f0158;
L_001f014c:;
    /* nop/hint */
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x48u));
L_001f0158:;
    r3 = (0x1f0160u) + (0x2d0u);
    r1 = 0x2u;
    r2 = 0x8du;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r1 = (r1) + (r0);
    r0 = (r2) + (r3);
    r2 = (r1) + (r5);
    r1 = (r0) + (r4);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = 0x136u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r7 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r5);
    r3 = (r3) + (r12);
    r1 = (r3) + (r4);
    r0 = _cfg_rd16s(r8);
    r3 = 0x8du;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001f0320; }
    r11 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r9 = _cfg_rd32(r11);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001f023c; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_001f023c:;
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r9 = 0x97u;
    r2 = 0x58u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r4);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r10) + (0x13cu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x59u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r4);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r9 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r9);
    r2 = (r9) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r1);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_001f0320; }
    r2 = _cfg_rd32((r9 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_001f0320:;
    r1 = _cfg_rd16s((r6 + 0xau));
    r3 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r3) + (r1);
    r0 = _cfg_rd16(r8);
    r1 = (r2) + (r12);
    r2 = (r3) + (r5);
    r1 = (r1) + (r4);
    r3 = 0x9cu;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x390u);
    r0 = __h18_call_0029e990(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (N == V) { r0 = (~(0x0u)); }
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = 0x144u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (0x1f0390u) + (0xa0u);
    r2 = 0x8du;
    r1 = 0x8u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r6);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r5);
    r1 = (r0) + (r4);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
L_001f03c0:;
    r0 = (r10) + (0x400u);
    r5 = (sp) + (0x20u);
    r2 = _cfg_rd16s((r0 + 0x74u));
    r1 = _cfg_rd16s((r0 + 0x72u));
    r12 = 0x0u;
    r3 = 0x97u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = 0x21u;
    r3 = 0x1fu;
    r0 = _cfg_rd16s((r0 + 0x76u));
    r6 = 0x23u;
    r4 = 0x22u;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (sp) + (0x14u);
    r1 = 0x20u;
    _cfg_wr32((sp + 0xcu), r3);
    _cfg_wr32((sp + 0x10u), r2);
    _cfg_wr32(sp, r6);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r5 = 0x24u;
    r0 = (sp) + (0x4u);
    r12 = 0x25u;
    r3 = r5;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    goto L_001f0434;
L_001f0434:;
    r2 = _cfg_rd32((sp + 0xb0u));
    r0 = _cfg_rd32((sp + 0x64u));
    r1 = r2;
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
L_001f0444:;
    sp = (sp) + (0xa8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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


} // namespace smt4::ui
