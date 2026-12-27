#include "camp/app_store.h"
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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif


extern "C" u32 __h18_call_0019d9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0019d9d4"); // 0x0019d9d4
extern "C" u32 __h18_call_00217538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00217538"); // 0x00217538
extern "C" u32 __h18_call_0024603c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024603c"); // 0x0024603c
extern "C" u32 __h18_call_002486ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002486ec"); // 0x002486ec
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ba44"); // 0x0024ba44
extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
extern "C" u32 __h18_call_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c"); // 0x002a2f1c
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


namespace smt4::camp {

//
s32 Ui_DemonicaAppStore_Decompiled(AppStoreWork* work, u32 purchase_confirm) {
    if (work == nullptr) {
        return 0;
    }

    // Burroughs App Store Controller:
    // 1. Checks if Flynn has sufficient AP for selected Demonica application.
    // 2. Unlocks application bitflag (e.g. Skill Expansion 1-4, Party Slot 1-4).
    // 3. Deducts AP and plays Burroughs chime.
    if (purchase_confirm == 1) {
        if (work->current_ap >= work->app_cost) {
            work->current_ap -= work->app_cost;
            work->purchase_result = 1;
            return 1;
        } else {
            work->purchase_result = 2; // Insufficient AP
            return 0;
        }
    }

    return 0;
}
// DECOMP_FUNC(0x00325478, 5072)


//
extern "C" u32 __h18_lift_00325478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_DemonicaAppStore");
extern "C" u32 __h18_lift_00325478(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[376];
    _cfg_zero_sp(sp_buf, 376u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 376));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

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
    r1 = (r0) + (0x30u);
    r6 = r0;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0xf4u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r0 + 0x28u));
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((sp + 0xacu), r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003254b0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0032683c; }
L_003254b0:;
    r0 = _cfg_rd32((r4 + 0x40u));
    _cfg_wr32((sp + 0xb4u), r0);
    r1 = _cfg_rd32((r4 + 0x38u));
    r0 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x48u), r1);
    r0 = __h18_call_0019d9d4(r0, r1, r2, r3);
    r0 = 0x472520u;
    r5 = 0x4ea81cu;
    r6 = (r6) + (0x10u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r5) + (0x100u);
    r0 = (r5) + (0x120u);
    r2 = (r5) + (0x120u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = (r4) + (0x7cu);
    s[0] = _cfg_rd32((r4 + 0x7cu));
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[31] = _cfg_rd32(r1);
    s[30] = _cfg_rd32((r1 + 0x4u));
    s[29] = _cfg_rd32((r1 + 0x8u));
    s[28] = _cfg_rd32((r1 + 0xcu));
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r1 + 0xcu), s[3]);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[26] = _cfg_rd32(r1);
    s[25] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[24] = _cfg_rd32((r1 + 0x8u));
    s[23] = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x108u), s[0]);
    r2 = _cfg_rd32(r1);
    { u32 _b = r6;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((sp + 0xa0u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((sp + 0xe4u), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0xf0u), r2);
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xecu), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r1 = 0x472530u;
    r0 = (r5) + (0x100u);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r5 + 0x10cu), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_0024603c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x84u));
    s[1] = _cfg_rd32((r5 + 0x100u));
    r1 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[17] = 0x3f800000u;
    _cfg_wr32((r5 + 0x110u), r1);
    _cfg_wr32((r5 + 0x114u), r1);
    _cfg_wr32((r5 + 0x118u), r1);
    _cfg_wr32((r5 + 0x11cu), r1);
    _cfg_wr32((r5 + 0x11cu), s[17]);
    s[0] = _cfg_rd32((r5 + 0x100u));
    r0 = (r5) + (0x104u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[16] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    r0 = __h18_call_00217538(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x48u));
    s[0] = _cfg_rd32((r4 + 0x44u));
    s[2] = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x7cu), s[0]);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x98u), r1);
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[1] = 0x40000000u;
    _cfg_wr32((sp + 0x78u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[3] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x5cu), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    _cfg_wr32((sp + 0xb0u), s[0]);
    r0 = _cfg_rd32((r5 + 0x10cu));
    if (!Z && (N == V)) { r8 = 0x472550u; }
    _cfg_wr32((sp + 0x64u), r0);
    s[0] = _cfg_rd32((sp + 0x7cu));
    _cfg_wr32((sp + 0x8cu), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    _cfg_wr32((sp + 0xccu), s[0]);
    if (Z || (N != V)) { goto L_0032683c; }
L_003256c8:;
    r0 = _cfg_rd32((sp + 0xacu));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003265e4; }
    r0 = _cfg_rd32((sp + 0xacu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) & (0xff000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!C || Z) { goto L_003265f4; }
    r1 = (r0) + (0xc0000000u);
    r0 = _cfg_rd32((sp + 0xacu));
    r4 = (sp) + (0x14u);
    r3 = (r5) + (0x104u);
    s[16] = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd32((sp + 0xacu));
    s[0] = _cfg_rd32((sp + 0x10u));
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32(r0);
    r0 = 0x6667u;
    r12 = _cfg_rd32((r1 + 0x8u));
    r2 = _cfg_rd16((r1 + 0x2u));
    r1 = (r5) + (0x110u);
    r4 = _cfg_rd32((r12 + 0x30u));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((sp + 0x5cu));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r2))) * (static_cast<s32>(static_cast<s16>(r0))));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    s[7] = s[0];
    s[1] = _cfg_rd32((sp + 0x78u));
    r2 = _cfg_asr32(r0, 17u);
    _cfg_wr32((r5 + 0x110u), s[1]);
    _cfg_wr32((r5 + 0x114u), s[0]);
    r3 = _cfg_rd32((sp + 0xb0u));
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    _cfg_wr32((r5 + 0x118u), r3);
    r2 = _cfg_rd32((sp + 0x64u));
    s[4] = r3;
    r9 = _cfg_asr32(r0, 1u);
    _cfg_wr32((r1 + 0xcu), r2);
    s[5] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[6] = _cfg_rd32(r1);
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[8] = _cfg_rd32((r5 + 0x100u));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    r0 = (r5) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[8]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003257d8; }
    s[4] = s[3];
    s[5] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) + (0x4u);
    _cfg_wr32(r0, s[5]);
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
L_003257d8:;
    r1 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x68u), r1);
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0x6cu), r3);
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r11 = _cfg_rd32(_a); r0 = _wb; }
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = 0x40c90fdbu;
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = 0x4222f983u;
    s[22] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    s[20] = _cfg_u32(_cfg_f32(s[21]) - _cfg_f32(s[1]));
    s[0] = s[22];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x8cu));
    r2 = (sp) + (0x68u);
    r0 = (r5) + (0x100u);
    s[27] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r5 + 0x10cu), r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r11);
    }
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[0] = s[22];
    s[19] = _cfg_rd32((r5 + 0x100u));
    s[18] = _cfg_rd32((r5 + 0x104u));
    s[17] = _cfg_rd32((r5 + 0x108u));
    s[16] = _cfg_rd32((r5 + 0x10cu));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x5cu));
    r3 = _cfg_rd32((sp + 0xb0u));
    r12 = _cfg_rd32((sp + 0x64u));
    r1 = _cfg_rd32((sp + 0x78u));
    s[1] = _cfg_rd32((sp + 0x8cu));
    r0 = (r5) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    s[22] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r2 = (r5) + (0x100u);
    s[1] = _cfg_rd32((sp + 0xccu));
    s[2] = _cfg_rd32((r5 + 0x100u));
    r1 = (r5) + (0x120u);
    r0 = (r5) + (0x100u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[27]));
    _cfg_wr32((r5 + 0x100u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x104u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x108u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x10cu), s[1]);
    r3 = _cfg_rd32((sp + 0x6cu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r2 = (r5) + (0x120u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r1 = _cfg_rd32((sp + 0x68u));
    _cfg_wr32((r5 + 0x10cu), r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r11);
    }
    r1 = (r5) + (0x100u);
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[1] = _cfg_rd32((r5 + 0x120u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x124u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_rd32((r5 + 0x128u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x12cu));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x10cu));
    r6 = _cfg_rd32((r5 + 0x108u));
    _cfg_wr32((r5 + 0x12cu), r1);
    _cfg_wr32((r5 + 0x128u), r6);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r5 + 0x110u), s[19]);
    _cfg_wr32((r5 + 0x114u), s[18]);
    _cfg_wr32((r5 + 0x118u), s[17]);
    _cfg_wr32((r5 + 0x11cu), s[16]);
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((r5 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x110u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x114u));
    s[1] = _cfg_rd32((r5 + 0x104u));
    r0 = (r5) + (0x100u);
    s[4] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x114u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x118u));
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x118u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_rd32((r5 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x11cu), s[0]);
    s[7] = _cfg_rd32((r5 + 0x110u));
    s[10] = _cfg_rd32((r5 + 0x114u));
    s[9] = _cfg_rd32((r5 + 0x118u));
    s[8] = _cfg_rd32((r5 + 0x11cu));
    s[3] = _cfg_rd32((r5 + 0x108u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    goto L_00325a28;
L_00325a28:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    _cfg_vcmp_f(s[1], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00325a5c; }
    s[2] = s[3];
    s[3] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[4] = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r0, s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[4]);
L_00325a5c:;
    s[0] = r9;
    s[4] = 0x40490fdbu;
    s[5] = 0x40800000u;
    s[3] = _cfg_rd32((r5 + 0x100u));
    s[2] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    s[6] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[27] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    if (Z || (N != V)) { goto L_003267f8; }
L_00325a90:;
    _cfg_wr32((r5 + 0x100u), s[3]);
    _cfg_wr32((r5 + 0x104u), s[2]);
    _cfg_wr32((r5 + 0x108u), s[1]);
    _cfg_wr32((r5 + 0x10cu), s[0]);
    r3 = (sp) + (0x10u);
    r1 = (r5) + (0x110u);
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r2 = (r5) + (0x100u);
    r0 = r5;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r1 = r2;
    s[11] = _cfg_rd32((r5 + 0x118u));
    s[6] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[12] = _cfg_rd32((r5 + 0x114u));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[11]));
    s[13] = _cfg_rd32((r5 + 0x110u));
    s[5] = _cfg_rd32((r5 + 0x100u));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[13]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[12]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[5]) * _cfg_f32(s[11])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[6]) * _cfg_f32(s[13])));
    _cfg_wr32(r2, s[3]);
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    _cfg_wr32((r2 + 0x4u), s[2]);
    _cfg_wr32((r2 + 0x8u), s[1]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[2] = 0x0u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00325b38; }
    s[4] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r1, s[4]);
    s[3] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[3]);
    s[5] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x8u), s[5]);
L_00325b38:;
    r3 = (r0) + (0x104u);
    s[6] = _cfg_rd32((r0 + 0x100u));
    s[11] = _cfg_rd32((r0 + 0x10cu));
    r1 = r8;
    { u32 _b = r3;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) + (0x114u);
    _cfg_wr32((r0 + 0x110u), s[6]);
    _cfg_wr32((r0 + 0x11cu), s[11]);
    s[3] = s[28];
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    s[1] = s[30];
    _cfg_wr32((r0 + 0x100u), s[19]);
    _cfg_wr32((r0 + 0x104u), s[18]);
    _cfg_wr32((r0 + 0x108u), s[17]);
    _cfg_wr32((r0 + 0x10cu), s[16]);
    _cfg_wr32(r8, s[19]);
    _cfg_wr32((r1 + 0x4u), s[18]);
    _cfg_wr32((r1 + 0x8u), s[17]);
    _cfg_wr32((r1 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x18u), s[19]);
    r2 = _cfg_rd32((r1 + 0x4u));
    s[2] = s[29];
    r3 = (r0) + (0x114u);
    _cfg_wr32((r4 + 0x1cu), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    r12 = r8;
    _cfg_wr32((r4 + 0x20u), r2);
    r2 = (r0) + (0x110u);
    { u32 _b = r2;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    s[13] = _cfg_rd32(_b + 8u);
    s[14] = _cfg_rd32(_b + 12u);
    }
    r2 = (r0) + (0x100u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    _cfg_wr32(_b + 8u, s[13]);
    _cfg_wr32(_b + 12u, s[14]);
    }
    r2 = (r0) + (0x110u);
    _cfg_wr32((r0 + 0x110u), s[31]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r3 = r2;
    s[2] = _cfg_rd32((r0 + 0x110u));
    s[1] = _cfg_rd32((r0 + 0x100u));
    r2 = (r0) + (0x100u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x104u));
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x108u));
    s[2] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[1]);
    s[11] = _cfg_rd32((r0 + 0x10cu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r2 = (r0) + (0x120u);
    _cfg_wr32((r0 + 0x12cu), s[11]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r2 = (r0) + (0x100u);
    _cfg_wr32((r0 + 0x100u), s[19]);
    _cfg_wr32((r0 + 0x104u), s[18]);
    _cfg_wr32((r0 + 0x108u), s[17]);
    _cfg_wr32((r0 + 0x10cu), s[16]);
    _cfg_wr32(r3, s[19]);
    _cfg_wr32((r3 + 0x4u), s[18]);
    _cfg_wr32((r3 + 0x8u), s[17]);
    _cfg_wr32((r3 + 0xcu), s[16]);
    s[2] = _cfg_rd32((r0 + 0x120u));
    s[1] = _cfg_rd32((r0 + 0x100u));
    r3 = (r0) + (0x120u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x104u));
    s[2] = _cfg_rd32((r0 + 0x124u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x108u));
    s[2] = _cfg_rd32((r0 + 0x128u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r0 + 0x12cu));
    s[1] = _cfg_rd32((r0 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[1]);
    s[2] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_rd32((r2 + 0x8u));
    s[11] = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32(r1, s[2]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[3]);
    _cfg_wr32((r1 + 0xcu), s[11]);
    _cfg_wr32((r4 + 0xcu), s[2]);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r4 + 0x10u), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r4 + 0x14u), r2);
    s[11] = _cfg_rd32((r3 + 0xcu));
    r2 = (r0) + (0x100u);
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r3 = r2;
    _cfg_wr32((r0 + 0x10cu), s[11]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r2 = (r0) + (0x110u);
    s[2] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x110u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x114u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[2] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x118u), s[1]);
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x11cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x11cu), s[1]);
    s[11] = _cfg_rd32((r0 + 0x11cu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r1 + 0xcu), s[11]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr32((r4 + 0x24u), s[1]);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r4 + 0x28u), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r4 + 0x2cu), r2);
    _cfg_wr32(r3, s[6]);
    r2 = (r3) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r2 = (r0) + (0x100u);
    _cfg_wr32((r3 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x110u), s[26]);
    _cfg_wr32((r0 + 0x114u), s[25]);
    _cfg_wr32((r0 + 0x118u), s[24]);
    _cfg_wr32((r0 + 0x11cu), s[23]);
    s[2] = _cfg_rd32((r0 + 0x110u));
    s[1] = _cfg_rd32((r0 + 0x100u));
    r3 = (r0) + (0x110u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x104u));
    s[2] = _cfg_rd32((r0 + 0x114u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x108u));
    s[2] = _cfg_rd32((r0 + 0x118u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x10cu));
    r3 = r2;
    r7 = (r3) + (0x4u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[1]);
    s[3] = _cfg_rd32(r3);
    s[11] = _cfg_rd32((r3 + 0xcu));
    r3 = (r0) + (0x120u);
    { u32 _b = r7;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r7 = (r0) + (0x124u);
    _cfg_wr32((r0 + 0x120u), s[3]);
    _cfg_wr32((r0 + 0x12cu), s[11]);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32(r2, s[19]);
    _cfg_wr32((r2 + 0x4u), s[18]);
    _cfg_wr32((r2 + 0x8u), s[17]);
    _cfg_wr32((r2 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x110u), s[19]);
    _cfg_wr32((r0 + 0x114u), s[18]);
    _cfg_wr32((r0 + 0x118u), s[17]);
    _cfg_wr32((r0 + 0x11cu), s[16]);
    s[2] = _cfg_rd32((r0 + 0x120u));
    s[1] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32(r2, s[1]);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0x124u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r2 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[2] = _cfg_rd32((r0 + 0x128u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r2 + 0x8u), s[1]);
    s[2] = _cfg_rd32((r0 + 0x12cu));
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r2 + 0xcu), s[1]);
    s[3] = _cfg_rd32(r2);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[11] = _cfg_rd32((r2 + 0xcu));
    goto L_00325e44;
L_00325e44:;
    _cfg_wr32(r1, s[3]);
    _cfg_wr32((r1 + 0x4u), s[2]);
    _cfg_wr32((r1 + 0x8u), s[1]);
    _cfg_wr32((r1 + 0xcu), s[11]);
    _cfg_wr32(r4, s[3]);
    s[1] = _cfg_rd32((r1 + 0x4u));
    r1 = r2;
    _cfg_wr32((r4 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[17] = s[9];
    _cfg_wr32((r4 + 0x8u), s[1]);
    s[1] = _cfg_rd32((r3 + 0x8u));
    s[11] = _cfg_rd32((r3 + 0xcu));
    s[18] = s[8];
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0xdcu);
    _cfg_wr32((r2 + 0x8u), s[1]);
    _cfg_wr32((r2 + 0xcu), s[11]);
    s[19] = s[7];
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    s[16] = s[10];
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[2] = _cfg_rd32(r1);
    r2 = r12;
    s[3] = s[28];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x110u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x114u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x118u), s[1]);
    s[2] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x11cu));
    r1 = r0;
    r7 = (r1) + (0x114u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = s[29];
    _cfg_wr32((r0 + 0x11cu), s[1]);
    _cfg_wr32((sp + 0xe8u), s[6]);
    _cfg_wr32((sp + 0x54u), s[0]);
    r0 = (r0) + (0x110u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r3 = (r1) + (0x104u);
    s[1] = s[30];
    { u32 _b = r0;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    s[9] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    _cfg_wr32(_b + 8u, s[9]);
    }
    _cfg_wr32((r4 + 0x30u), s[7]);
    r0 = _cfg_rd32((r12 + 0x4u));
    s[7] = s[19];
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = _cfg_rd32((r12 + 0x8u));
    r12 = (r1) + (0x110u);
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr32((r1 + 0x100u), s[7]);
    r0 = (r4) + (0x3cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r3 = (r2) + (0x4u);
    _cfg_wr32(r2, s[7]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    _cfg_wr32((r4 + 0x54u), s[7]);
    r3 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r4 + 0x58u), r3);
    r3 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r4 + 0x5cu), r3);
    _cfg_wr32((r1 + 0x100u), s[6]);
    _cfg_wr32((r1 + 0x10cu), s[0]);
    r3 = (r1) + (0x104u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    _cfg_wr32((r1 + 0x110u), s[31]);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    s[2] = _cfg_rd32((r1 + 0x110u));
    s[1] = _cfg_rd32((r1 + 0x100u));
    r3 = (r1) + (0x100u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x104u));
    s[2] = _cfg_rd32((r1 + 0x114u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x108u));
    s[2] = _cfg_rd32((r1 + 0x118u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r12 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x10cu), s[1]);
    s[7] = _cfg_rd32((r1 + 0x10cu));
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r3 = (r1) + (0x120u);
    _cfg_wr32((r1 + 0x12cu), s[7]);
    s[7] = s[19];
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r3 = (r1) + (0x104u);
    _cfg_wr32((r1 + 0x100u), s[7]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r3 = (r12) + (0x4u);
    _cfg_wr32(r12, s[7]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r3 = (r1) + (0x100u);
    _cfg_wr32((r12 + 0xcu), s[18]);
    s[2] = _cfg_rd32((r1 + 0x120u));
    s[1] = _cfg_rd32((r1 + 0x100u));
    r12 = (r1) + (0x120u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x104u));
    s[2] = _cfg_rd32((r1 + 0x124u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x108u));
    s[2] = _cfg_rd32((r1 + 0x128u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r1 + 0x12cu));
    s[1] = _cfg_rd32((r1 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x10cu), s[1]);
    s[7] = _cfg_rd32((r1 + 0x10cu));
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r2 + 0xcu), s[7]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr32((r0 + 0xcu), s[1]);
    r3 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r0 + 0x10u), r3);
    r3 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r0 + 0x14u), r3);
    s[7] = _cfg_rd32((r12 + 0xcu));
    r3 = (r1) + (0x100u);
    { u32 _b = r12;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r12 = r3;
    _cfg_wr32((r1 + 0x10cu), s[7]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r3 = (r1) + (0x110u);
    s[2] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x110u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[2] = _cfg_rd32((r12 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x114u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[2] = _cfg_rd32((r12 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x118u), s[1]);
    s[2] = _cfg_rd32((r12 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x11cu), s[1]);
    s[7] = _cfg_rd32((r1 + 0x11cu));
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r2 + 0xcu), s[7]);
    s[7] = s[19];
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr32((r0 + 0x24u), s[1]);
    r3 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r0 + 0x28u), r3);
    r3 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32(r12, s[6]);
    r3 = (r12) + (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r3 = (r1) + (0x100u);
    _cfg_wr32((r12 + 0xcu), s[0]);
    _cfg_wr32((r1 + 0x110u), s[26]);
    _cfg_wr32((r1 + 0x114u), s[25]);
    _cfg_wr32((r1 + 0x118u), s[24]);
    _cfg_wr32((r1 + 0x11cu), s[23]);
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x110u));
    r12 = (r1) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r12 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    r12 = r3;
    r3 = (r1) + (0x120u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r3 = (r1) + (0x114u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[7]);
    r12 = _b + 4u;
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    _cfg_wr32((r1 + 0x110u), s[7]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r3 = (r1) + (0x100u);
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x120u));
    r12 = r3;
    r3 = (r1) + (0x120u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x124u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x128u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    r1 = (r5) + (0x100u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x8u));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[27]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[21] = _cfg_u32(_cfg_f32(s[21]) + _cfg_f32(s[27]));
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r8 = r2;
    r4 = (r0) + (0x3cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = (r5) + (0x110u);
    s[0] = _cfg_rd32((r5 + 0x110u));
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x110u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x114u));
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x114u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x118u));
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x118u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x11cu));
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x11cu), s[0]);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r0 + 0x30u), s[0]);
    r1 = _cfg_rd32((r2 + 0x4u));
    r2 = s[20];
    _cfg_wr32((r0 + 0x34u), r1);
    r1 = 0x40490fdbu;
    r3 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    _cfg_wr32((r0 + 0x38u), r3);
    if (Z || (N != V)) { goto L_0032627c; }
    r0 = 0x0u;
    s[0] = 0x40490fdbu;
    s[20] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[0]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[2] = 0x3f733333u;
    s[1] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[0] = _cfg_rd32((sp + 0x7cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8cu), s[0]);
L_0032627c:;
    s[0] = 0x4222f983u;
    _cfg_wr32((sp + 0x50u), s[22]);
    s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[4] = _cfg_rd32((sp + 0x8cu));
    s[1] = _cfg_rd32((sp + 0x5cu));
    s[2] = _cfg_rd32((sp + 0xb0u));
    s[22] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[3] = _cfg_rd32((sp + 0x64u));
    r0 = (r5) + (0x100u);
    s[0] = _cfg_rd32((sp + 0x78u));
    r1 = (r5) + (0x120u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = (r5) + (0x100u);
    s[3] = r10;
    s[1] = _cfg_rd32((sp + 0xccu));
    s[2] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((sp + 0x50u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x104u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x108u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = r11;
    _cfg_wr32((r5 + 0x10cu), s[1]);
    s[1] = _cfg_rd32((sp + 0x6cu));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r0 = (r5) + (0x104u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    s[4] = _cfg_rd32((sp + 0x68u));
    _cfg_wr32((r5 + 0x100u), s[4]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = 0x0u;
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x120u));
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x124u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_rd32((r5 + 0x128u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x12cu));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[2] = _cfg_rd32((r5 + 0x100u));
    _cfg_wr32((sp + 0xd8u), s[2]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    _cfg_wr32((sp + 0xc8u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    _cfg_wr32((sp + 0x20u), s[1]);
    r7 = _cfg_rd32((r5 + 0x10cu));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = 0x3f000000u;
    s[2] = 0x40000000u;
    s[3] = 0x3eb2b8c2u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = (sp) + (0x10u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    r0 = __h18_call_002486ec(r0, r1, r2, r3);
    r0 = (r5) + (0x100u);
    s[1] = _cfg_rd32((sp + 0xc8u));
    s[2] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_rd32((sp + 0xd8u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r5 + 0x10cu), r7);
    r0 = __h18_call_0024603c(r0, r1, r2, r3);
    r2 = (r5) + (0x100u);
    r0 = (r5) + (0x120u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r5) + (0x114u);
    s[11] = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = (r5) + (0x100u);
    _cfg_wr32((r5 + 0x110u), s[19]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((r5 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x110u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x114u));
    s[1] = _cfg_rd32((r5 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x114u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x118u));
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x118u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_rd32((r5 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x11cu), s[0]);
    s[2] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[3] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[7] = _cfg_rd32((r5 + 0x110u));
    s[10] = _cfg_rd32((r5 + 0x114u));
    s[9] = _cfg_rd32((r5 + 0x118u));
    s[8] = _cfg_rd32((r5 + 0x11cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[11], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0032649c; }
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r0, s[4]);
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[2]);
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[1]);
L_0032649c:;
    s[3] = _cfg_rd32(r2);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32(r2, s[7]);
    _cfg_wr32((r2 + 0x4u), s[10]);
    _cfg_wr32((r2 + 0x8u), s[9]);
    _cfg_wr32((r2 + 0xcu), s[8]);
    _cfg_wr32((r5 + 0x110u), s[19]);
    r1 = (r5) + (0x114u);
    r0 = (r5) + (0x100u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    s[4] = _cfg_rd32((r5 + 0x100u));
    s[5] = _cfg_rd32((r5 + 0x110u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r5 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r5 + 0x104u));
    s[5] = _cfg_rd32((r5 + 0x114u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r5 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r5 + 0x108u));
    s[5] = _cfg_rd32((r5 + 0x118u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r5 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r5 + 0x11cu));
    s[4] = _cfg_rd32((r5 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r5 + 0x10cu), s[4]);
    s[6] = _cfg_rd32((r5 + 0x100u));
    s[4] = _cfg_rd32((r5 + 0x104u));
    s[12] = _cfg_rd32((r5 + 0x108u));
    s[5] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[12]) * _cfg_f32(s[12])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[5])));
    _cfg_vcmp_f(s[4], s[11], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00326550; }
    s[13] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[4]));
    s[5] = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r0, s[13]);
    s[6] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[4]));
    _cfg_wr32((r0 + 0x4u), s[6]);
    s[5] = _cfg_u32(_cfg_f32(s[12]) / _cfg_f32(s[4]));
    _cfg_wr32((r0 + 0x8u), s[5]);
L_00326550:;
    r2 = (sp) + (0xdcu);
    s[12] = _cfg_rd32((sp + 0xe8u));
    s[6] = _cfg_rd32((sp + 0x54u));
    r0 = (r5) + (0x114u);
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r5 + 0x110u), s[12]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    r0 = (r5) + (0x120u);
    s[5] = _cfg_rd32((r5 + 0x100u));
    s[14] = _cfg_rd32((r5 + 0x110u));
    s[4] = _cfg_rd32((r5 + 0x104u));
    s[12] = _cfg_rd32((r5 + 0x114u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[14]));
    s[6] = _cfg_rd32((r5 + 0x108u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[12]));
    s[13] = _cfg_rd32((r5 + 0x118u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[13]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    _cfg_vcmp_f(s[4], s[11], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00326638; }
    _cfg_wr32(r0, s[26]);
    _cfg_wr32((r0 + 0x4u), s[25]);
    _cfg_wr32((r0 + 0x8u), s[24]);
    r1 = (r4) - (0xcu);
    _cfg_wr32((r0 + 0xcu), s[23]);
    goto L_0032665c;
L_003265e4:;
    r1 = _cfg_rd32((sp + 0xacu));
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x8u), r0);
    goto L_003267f8;
L_003265f4:;
    r1 = _cfg_rd32((sp + 0xb4u));
    r0 = (~(0x0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((sp + 0xacu));
    _cfg_wr32((r1 + 0x4u), r0);
    if (Z || (N != V)) { goto L_00326814; }
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xb4u));
    /* nop/hint */
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xacu));
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) - (r1);
    r0 = _cfg_rd32((sp + 0xacu));
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00326814;
L_00326638:;
    s[4] = _cfg_rd32((sp + 0xa0u));
    r1 = (r4) - (0x3cu);
    _cfg_wr32(r0, s[4]);
    s[4] = _cfg_rd32((sp + 0xe4u));
    _cfg_wr32((r0 + 0x4u), s[4]);
    s[4] = _cfg_rd32((sp + 0xf0u));
    _cfg_wr32((r0 + 0x8u), s[4]);
    s[4] = _cfg_rd32((sp + 0xecu));
    _cfg_wr32((r0 + 0xcu), s[4]);
L_0032665c:;
    _cfg_wr32((r5 + 0x100u), s[3]);
    _cfg_wr32((r5 + 0x104u), s[2]);
    _cfg_wr32((r5 + 0x108u), s[1]);
    _cfg_wr32((r5 + 0x10cu), s[0]);
    s[5] = _cfg_rd32((sp + 0x10u));
    s[4] = _cfg_rd32((sp + 0x14u));
    s[6] = _cfg_rd32((sp + 0x18u));
    s[12] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r5 + 0x110u), s[5]);
    _cfg_wr32((r5 + 0x114u), s[4]);
    _cfg_wr32((r5 + 0x118u), s[6]);
    _cfg_wr32((r5 + 0x11cu), s[12]);
    s[14] = _cfg_rd32((r5 + 0x104u));
    s[15] = _cfg_rd32((r5 + 0x118u));
    r0 = (r5) + (0x100u);
    s[16] = _cfg_rd32((r5 + 0x114u));
    s[6] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[15]));
    s[12] = _cfg_rd32((r0 + 0x8u));
    s[17] = _cfg_rd32((r5 + 0x110u));
    s[13] = _cfg_rd32(r0);
    r3 = r5;
    s[5] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[16]));
    r2 = (r5) + (0x110u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) - (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[13]) * _cfg_f32(s[15])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    _cfg_wr32(r0, s[6]);
    s[12] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    _cfg_wr32((r0 + 0x4u), s[5]);
    _cfg_wr32((r0 + 0x8u), s[4]);
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[12])));
    _cfg_vcmp_f(s[4], s[11], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00326710; }
    s[11] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[4]));
    s[12] = s[5];
    s[5] = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r0, s[11]);
    s[6] = _cfg_u32(_cfg_f32(s[12]) / _cfg_f32(s[4]));
    _cfg_wr32((r0 + 0x4u), s[6]);
    s[12] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[4]));
    _cfg_wr32((r0 + 0x8u), s[12]);
L_00326710:;
    r0 = (r3) + (0x120u);
    s[4] = _cfg_rd32((r3 + 0x128u));
    s[11] = _cfg_rd32((r3 + 0x12cu));
    r6 = (r6) + (0x1u);
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    _cfg_wr32((r2 + 0x8u), s[4]);
    _cfg_wr32((r2 + 0xcu), s[11]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r2 = (r3) + (0x110u);
    s[5] = _cfg_rd32((r3 + 0x110u));
    s[4] = _cfg_rd32((r3 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r3 + 0x104u));
    s[5] = _cfg_rd32((r3 + 0x114u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r3 + 0x108u));
    s[5] = _cfg_rd32((r3 + 0x118u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r3 + 0x11cu));
    s[4] = _cfg_rd32((r3 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x10cu), s[4]);
    s[4] = _cfg_rd32(r1);
    _cfg_wr32(r8, s[4]);
    s[4] = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r8 + 0x4u), s[4]);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r8 + 0x8u), r1);
    s[6] = r1;
    s[11] = _cfg_rd32((r8 + 0xcu));
    { u32 _b = r8;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r3 + 0x11cu), s[11]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[4] = _cfg_rd32((r3 + 0x100u));
    s[5] = _cfg_rd32((r3 + 0x110u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r3 + 0x104u));
    s[5] = _cfg_rd32((r3 + 0x114u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r3 + 0x108u));
    s[5] = _cfg_rd32((r3 + 0x118u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r3 + 0x11cu));
    s[4] = _cfg_rd32((r3 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x10cu), s[4]);
    s[19] = _cfg_rd32((r3 + 0x100u));
    s[18] = _cfg_rd32((r3 + 0x104u));
    s[17] = _cfg_rd32((r3 + 0x108u));
    s[16] = _cfg_rd32((r3 + 0x10cu));
    if (N != V) { goto L_00325a90; }
L_003267f8:;
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xacu));
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0xacu));
    _cfg_wr32((r0 + 0x4u), r1);
L_00326814:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((sp + 0x98u), r0);
    r0 = _cfg_rd32((sp + 0xacu));
    r0 = (r0) + (0xcu);
    _cfg_wr32((sp + 0xacu), r0);
    r0 = _cfg_rd32((sp + 0x98u));
    r1 = _cfg_rd32((sp + 0x48u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_003256c8; }
L_0032683c:;
    sp = (sp) + (0xf4u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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

} // namespace smt4::camp
