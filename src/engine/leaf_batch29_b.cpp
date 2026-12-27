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

extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


extern "C" u32 __h18_call_0023f518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f518"); // 0x0023f518
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60


extern "C" u32 __h18_call_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ace0"); // 0x0026ace0
extern "C" u32 __h18_call_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbd40"); // 0x002bbd40
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c


extern "C" u32 __h18_call_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc"); // 0x002390dc
extern "C" u32 __h18_call_00263534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263534"); // 0x00263534
extern "C" u32 __h18_call_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ace0"); // 0x0026ace0


extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c32f0"); // 0x002c32f0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ac4"); // 0x00254ac4
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_002a882c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a882c"); // 0x002a882c
extern "C" u32 __h18_call_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adb14"); // 0x002adb14
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714



extern "C" u32 AsdTMTexTable_func_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4e28
extern "C" u32 EventEffect_func_0030a4fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0030a4fc
extern "C" u32 battle_func_0023e548(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e548
extern "C" u32 battle_func_00247170(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00247170
extern "C" u32 battle_func_00282e54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282e54
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ec78
extern "C" u32 battle_func_002934d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002934d4
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_00257744(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00257744
extern "C" u32 camp_func_002840b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002840b8
extern "C" u32 camp_func_002a6214(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6214
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 camp_func_0036110c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036110c
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002a1578(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a1578
extern "C" u32 engine_func_002a6444(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6444
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002b3ca0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b3ca0
extern "C" u32 engine_func_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf86c
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0bcc
extern "C" u32 engine_func_002c1a28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1a28
extern "C" u32 engine_func_002c3290(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3290
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ab8
extern "C" u32 engine_func_002cd934(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cd934
extern "C" u32 engine_func_0031c234(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0031c234
extern "C" u32 func_0014cfd4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014cfd4
extern "C" u32 func_0023d448(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023d448
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_002e1558(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e1558
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0f88
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002acd38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002acd38
extern "C" u32 ui_func_002b2530(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2530
extern "C" u32 ui_func_002b74a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b74a0
extern "C" u32 ui_func_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9f0
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c615c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c615c


extern "C" u32 camp_func_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c0fc
extern "C" u32 camp_func_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0fac
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 script_vm_func_0023df18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023df18


// Batch 29 B: exact ARM bytes; post-return literal words are preserved as data.

// DECOMP_FUNC(0x0020087c, 56)
extern "C" u32 engine_func_0020087c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002008a4; }
    r0 = engine_func_002cd934(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002008a0; }
    r0 = engine_func_0031c234(r0, r1, r2, r3);
    r0 = 0x1u;
L_002008a0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002008a4:;
    /* nop */
    r0 = EventEffect_func_0030a4fc(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00205b14, 80)
extern "C" u32 engine_func_00205b14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_00205b44; }
    r0 = 0x1u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00205b44:;
    r0 = ((r0) & 0xFFFFu);
    r0 = engine_func_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N != V) { r0 = 0x1u; }
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00208b00, 68)
extern "C" u32 script_vm_func_00208b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    if (static_cast<s32>(a0) < static_cast<s32>(0x0u)) return t0;
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (a0 - t4);
    u32 t6 = (t0 + (t3 << 0x2u));
    u32 t7 = (0x1u << t5);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x7d4u)));
    u32 t9 = (t7 | t8);
    *reinterpret_cast<u32*>((t6 + 0x7d4u)) = static_cast<u32>(t9);
    return t6;
}

// DECOMP_FUNC(0x00211c04, 76)
extern "C" u32 engine_func_00211c04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc70u;
    r0 = _cfg_rd8s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00211c3c; }
    r0 = 0x13u;
    r0 = AsdTMTexTable_func_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_00211c24:;
    r1 = r4;
    r0 = 0x13u;
    r0 = engine_func_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00211c24; }
L_00211c3c:;
    r0 = _cfg_rd8(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00211df4, 96)
extern "C" u32 battle_func_00211df4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211e34; }
    r0 = r4;
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00211e3c; }
    r1 = 0x1u;
    s[0] = 0xbe800000u;
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr8((r0 + 0x14u), r1);
L_00211e34:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00211e3c:;
    r1 = 0x0u;
    r0 = r4;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00217538, 88)
extern "C" u32 __h18_lift_00217538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00217538");
extern "C" u32 __h18_lift_00217538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4ea91cu;
    s[4] = 0x0u;
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00217584; }
    s[4] = s[3];
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r0, s[3]);
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[2]);
    s[4] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[4]);
L_00217584:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021f43c, 68)
extern "C" u32 __h18_lift_0021f43c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021f43c");
extern "C" u32 __h18_lift_0021f43c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x464fa8u;
    r0 = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = _cfg_rd32((r0 + 0x18u)); }
    if (N == V) { r4 = _cfg_rd32((r0 + 0x3c0u)); }
    if (N != V) { goto L_0021f478; }
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
    r0 = r4;
L_0021f478:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021f5bc, 44)
extern "C" u32 func_0021f5bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (static_cast<s32>(a0) < static_cast<s32>(0x0u)) ? (0x0u) : (a0);
    if (static_cast<s32>(a0) < static_cast<s32>(0x0u)) return t0;
    u32 t1 = (a1 + (a1 << 0x5u));
    u32 t2 = (t1 + (a1 << 0x7u));
    u32 t3 = (0x4d9880u + (t2 << 0x2u));
    u32 t4 = (t3 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x264u)));
    return t5;
}

// DECOMP_FUNC(0x0022033c, 88)
extern "C" u32 __h18_lift_0022033c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022033c");
extern "C" u32 __h18_lift_0022033c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[624];
    _cfg_zero_sp(sp_buf, 624u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 624));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x1f0u);
    r2 = 0x1u;
    r1 = sp;
    r0 = __h18_call_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220378; }
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002a882c(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00220378:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00220458, 80)
extern "C" u32 battle_func_00220458(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dfc0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
    if (Z) { goto L_002204a0; }
L_00220470:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x630u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00220494; }
    r0 = _cfg_rd32((r5 + 0x630u));
    r1 = 0x1u;
    r0 = ui_func_002b74a0(r0, r1, r2, r3);
L_00220494:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00220470; }
L_002204a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00226138, 80)
extern "C" u32 ui_func_00226138(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    if (Z || (N != V)) { goto L_00226180; }
    r0 = (r5) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) + (r4);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { r0 = 0x1u; }
    if (C && !Z) { _cfg_wr8((r5 + 0xcu), r0); }
    if (C && !Z) { goto L_00226180; }
    r2 = r4;
    r0 = ui_func_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + (r4);
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00226180:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00228244, 92)
extern "C" u32 ui_func_00228244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022826c; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x92u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00228274; }
L_0022826c:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00228274:;
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = battle_func_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (0x100u); }
    if (Z) { r0 = _cfg_rd16s((r0 + 0x92u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00228ac4, 80)
extern "C" u32 script_vm_func_00228ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r1;
    r5 = r2;
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r3 = 0x0u;
L_00228ad8:;
    r12 = (r0) + ((r3 << 3u));
    r1 = _cfg_rd32((r12 + 0x5a8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00228af4; }
    r1 = _cfg_rd32((r12 + 0x5acu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00228b04; }
L_00228af4:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x85u, N, Z, C, V);
    if (N != V) { goto L_00228ad8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00228b04:;
    r0 = (r0) + ((r3 << 3u));
    _cfg_wr32((r0 + 0x5a8u), r4);
    _cfg_wr32((r12 + 0x5acu), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022af30, 72)
extern "C" u32 __h18_lift_0022af30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022af30");
extern "C" u32 __h18_lift_0022af30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x464fa8u;
    r3 = r0;
    r2 = r1;
    r1 = r3;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_0022af70; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
    r0 = 0x1u;
L_0022af70:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022e244, 76)
extern "C" u32 unite_func_0022e244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0xa006u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd16s(r0);
    r1 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_0022e27c; }
    r0 = 0x64u;
    r0 = (r4) * (r0);
    r0 = ui_func_002c615c(r0, r1, r2, r3);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0022e280; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (C && !Z) { r0 = 0x64u; }
L_0022e27c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0022e280:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002339ac, 60)
extern "C" u32 __h18_lift_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac");
extern "C" u32 __h18_lift_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16s((r0 + 0x30u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002339dc; }
L_002339c4:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x30u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002339c4; }
L_002339dc:;
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x30u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002339e8, 60)
extern "C" u32 __h18_lift_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339e8");
extern "C" u32 __h18_lift_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16s((r0 + 0x5au));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00233a18; }
L_00233a00:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x5au));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00233a00; }
L_00233a18:;
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x5au), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002347f4, 76)
extern "C" u32 __h18_lift_002347f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002347f4");
extern "C" u32 __h18_lift_002347f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4221e4u;
    r4 = 0x0u;
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd16s((r5 + 0x5au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0023482c; }
L_00234814:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x5au));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00234814; }
L_0023482c:;
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x5au), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00236454, 92)
extern "C" u32 __h18_lift_00236454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236454");
extern "C" u32 __h18_lift_00236454(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r2 = 0x4u;
    r2 = (r2) & ~(r1); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002364a8; }
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002364a0; }
    s[1] = _cfg_rd32((r0 + 0x1cu));
    r2 = r0;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x2cu)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { r1 = (r1) | (0x100u); }
    if (Z) { _cfg_wr32((r2 + 0x3cu), r1); }
    if (Z) { goto L_002364a8; }
L_002364a0:;
    r1 = (r1) & ~(0x100u);
    _cfg_wr32((r0 + 0x3cu), r1);
L_002364a8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a11c, 64)
extern "C" u32 func_0023a11c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = camp_func_0036110c(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0023a150; }
    r0 = (((r0 << 22u)) >= 32u ? 0u : ((r0) << (((r0 << 22u)) & 31u)));
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_0023a150; }
    (void)_cfg_sub_f(r0, 0xb3u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xc961391au; }
    if (Z || (N != V)) { goto L_0023a154; }
L_0023a150:;
    r0 = 0x0u;
L_0023a154:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023b5f8, 88)
extern "C" u32 battle_func_0023b5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_logic_f((r1) & (0x8u), N, Z);
    r4 = r0;
    if (Z) { goto L_0023b618; }
    r1 = r2;
    r0 = 0x16u;
    r0 = battle_func_0023e548(r0, r1, r2, r3);
    goto L_0023b62c;
L_0023b618:;
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_0023b634; }
    r1 = r2;
    r0 = 0x16u;
    r0 = engine_func_002a6444(r0, r1, r2, r3);
L_0023b62c:;
    _cfg_wr32((r4 + 0x8u), r0);
L_0023b630:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0023b634:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0023b630; }
    r1 = r2;
    r0 = 0x16u;
    r0 = camp_func_002a6214(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023ecd8, 76)
extern "C" u32 camp_func_0023ecd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0023ed1c; }
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r1 = (r0) + (0x90u);
    r0 = 0x0u;
L_0023ecf0:;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { goto L_0023ed20; }
    r2 = _cfg_rd8((r1 + 0x4au));
    r3 = _cfg_rd8((r4 + 0x4au));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_0023ed20; }
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x400u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    r1 = (r1) + (0x204u);
    if (N != V) { goto L_0023ecf0; }
L_0023ed1c:;
    r0 = (~(0x0u));
L_0023ed20:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024c4bc, 68)
extern "C" u32 func_0024c4bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = r1;
    r5 = r2;
    r0 = func_0023d448(r0, r1, r2, r3);
    r2 = (r4) & (0x7u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r0 = (r0) + ((r6 << 3u));
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r0 = (r0) + (0xcf0u);
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (Z) { r1 = (r2) & ~(r1); }
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024de30, 72)
extern "C" u32 script_vm_func_0024de30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_0024de5c; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0024de70; }
    r0 = _cfg_rd16s((r0 + 0x74u));
    (void)_cfg_add_f(r0, 0x320u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0024de70; }
    goto L_0024de68;
L_0024de5c:;
    r0 = _cfg_rd16s((r0 + 0x74u));
    (void)_cfg_sub_f(r0, 0x320u, N, Z, C, V);
    if (N != V) { goto L_0024de70; }
L_0024de68:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0024de70:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024ec64, 92)
extern "C" u32 camp_func_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_0024ec78:;
    r2 = (r1) + (r0);
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd8s((r2 + 0xf0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0024ecac; }
    r3 = (r2) + ((r2 << 7u));
    r2 = (r3) + ((r2 << 8u));
    r2 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16((r2 + 0xd6u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0024ecac; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0024ecac:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0024ec78; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025382c, 80)
extern "C" u32 __h18_lift_0025382c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025382c");
extern "C" u32 __h18_lift_0025382c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[5] = s[0];
    s[6] = s[1];
    s[4] = s[2];
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    s[1] = 0x0u;
    s[3] = s[0];
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    _cfg_vcmp_f(s[0], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { s[0] = s[6]; }
    if (!C || Z) { goto L_00253874; }
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[4])); }
    if (C) { s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4])); }
L_00253874:;
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025452c, 64)
extern "C" u32 script_vm_func_0025452c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0x43e2a8u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    r1 = (r1) + (0x8cu);
    r2 = (r2) + (r1);
    r2 = (r2) + (0x9100u);
    r2 = _cfg_rd8s((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00254564; }
    r0 = (r2) + ((r2 << 7u));
    r0 = (r0) + ((r2 << 8u));
    r0 = (r1) + ((r0 << 2u));
    r0 = (r0) + (0x90u);
L_00254564:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002547cc, 68)
extern "C" u32 __h18_lift_002547cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002547cc");
extern "C" u32 __h18_lift_002547cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[3] = 0x0u;
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    if (N != V) { goto L_002547f4; }
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00254804; }
    goto L_00254800;
L_002547f4:;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00254804; }
L_00254800:;
    s[2] = s[1];
L_00254804:;
    _cfg_wr32(r0, s[2]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00256020, 88)
extern "C" u32 __h18_lift_00256020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256020");
extern "C" u32 __h18_lift_00256020(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r4 = r0;
    if (Z || (N != V)) { goto L_0025603c; }
    r0 = r1;
    r1 = r4;
    r4 = r0;
L_0025603c:;
    r0 = (r1) - (r4);
    r1 = (r0) + (0x1u);
    r0 = 0x435e48u;
    r2 = 0x41c64e6du;
    r3 = _cfg_rd32(r0);
    r2 = (r3) * (r2);
    r2 = (r2) + (0x3000u);
    r2 = (r2) + (0x39u);
    _cfg_wr32(r0, r2);
    r0 = (r2 >> 16u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r1) + (r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002564cc, 88)
extern "C" u32 __h18_lift_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002564cc");
extern "C" u32 __h18_lift_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x60u));
    r0 = _cfg_rd32((r0 + 0x64u));
    r4 = (r1) + (r0);
    r0 = r5;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025651c; }
L_002564f8:;
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_00256510; }
    r0 = _cfg_rd32(r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00256510:;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002564f8; }
L_0025651c:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002571c8, 84)
extern "C" u32 __h18_lift_002571c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002571c8");
extern "C" u32 __h18_lift_002571c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r0;
    r8 = r1;
    r6 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x1u; }
    if (Z || (N != V)) { goto L_00257218; }
L_002571e8:;
    r0 = _cfg_rd32((r7 + 0x10u));
    r1 = (r4) + ((r4 << 2u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r8;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r5 = (r5) + (0x4u);
    r4 = (r4) + (0x1u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_002571e8; }
L_00257218:;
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

// DECOMP_FUNC(0x0025a2bc, 92)
extern "C" u32 ui_func_0025a2bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e278u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r4 + 0xf2bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0025a304; }
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xe8u);
    r0 = _cfg_rd8s((r0 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025a30c; }
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0x174u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025a30c; }
L_0025a304:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0025a30c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025b920, 72)
extern "C" u32 script_vm_func_0025b920(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = battle_func_00282e54(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) - (0x1u);
    r2 = 0x100u;
    (void)_cfg_sub_f(r2, _cfg_asr32(r0, 3u), N, Z, C, V);
    if (!C) { r0 = 0x0u; }
    if (!C) { goto L_0025b964; }
    r1 = (r1) + (_cfg_asr32(r0, 3u));
    r0 = (r0) & (0x7u);
    r2 = 0x1u;
    r1 = _cfg_rd8((r1 + 0xf49u));
    r0 = ((r0) >= 32u ? 0u : ((r2) << ((r0) & 31u)));
    r0 = (r0) & (0xffu);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
L_0025b964:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025ccb8, 64)
extern "C" u32 __h18_lift_0025ccb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025ccb8");
extern "C" u32 __h18_lift_0025ccb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (N != V) { goto L_0025ccf0; }
    r2 = (r1) + ((r1 << 5u));
    r1 = (r2) + ((r1 << 7u));
    r2 = 0x4d9d88u;
    r1 = (r2) + ((r1 << 2u));
    r0 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x264u));
    _cfg_wr32((r0 + 0x58u), s[0]);
    _cfg_wr32((r0 + 0x68u), s[1]);
    _cfg_wr32((r0 + 0x78u), s[2]);
    r1 = _cfg_rd32((r0 + 0x88u));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x88u), r1);
L_0025ccf0:;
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

// DECOMP_FUNC(0x00262c64, 84)
extern "C" u32 ui_func_00262c64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r4 = 0x47d200u;
    r5 = r7;
    r6 = (r4) + (0x1000u);
    r0 = _cfg_rd32((r6 + 0x300u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00262cac; }
L_00262c84:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00262c98; }
    r0 = ui_func_002c0a6c(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_00262c98:;
    r0 = _cfg_rd32((r6 + 0x300u));
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x4cu);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00262c84; }
L_00262cac:;
    _cfg_wr32((r6 + 0x300u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026373c, 60)
extern "C" u32 func_0026373c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = func_002bbd40(r0, r1, r2, r3);
    r2 = (r4) & (0x7u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r0 = (r0) + (0x8u);
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (Z) { r1 = (r2) & ~(r1); }
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00263e60, 76)
extern "C" u32 __h18_lift_00263e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263e60");
extern "C" u32 __h18_lift_00263e60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4221d8u;
    r4 = 0x0u;
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd16s((r5 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00263e98; }
L_00263e80:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x30u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00263e80; }
L_00263e98:;
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x30u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00269fb0, 84)
extern "C" u32 camp_func_00269fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00269ff0; }
    r1 = 0x95d8u;
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00269fec; }
    r0 = _cfg_rd8((r0 + 0x430u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00269ff4; }
    r0 = script_vm_func_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00269ff4; }
L_00269fec:;
    r0 = 0x0u;
L_00269ff0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00269ff4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026b9a4, 72)
extern "C" u32 ui_func_0026b9a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_0026b9b8:;
    r2 = (r1) + ((r0 << 1u));
    r3 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16((r2 + 0x36u)); }
    if (!Z) { (void)_cfg_sub_f(r2, r4, N, Z, C, V); }
    if (!Z) { goto L_0026b9d8; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0026b9d8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0026b9b8; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026fcb4, 96)
extern "C" u32 script_vm_func_0026fcb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = 0x448e18u;
    r5 = 0x3e7u;
    r3 = r0;
    r0 = 0x0u;
L_0026fcc8:;
    r12 = ((r0 << 3u)) - (r0);
    r4 = (r12) + ((r0 << 4u));
    r12 = _cfg_rd32((r2 + (r4 << 2u)));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_0026fd00; }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_0026fcf4; }
    r12 = (r2) + ((r4 << 2u));
    r12 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_0026fd04; }
L_0026fcf4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { goto L_0026fcc8; }
L_0026fd00:;
    r0 = (~(0x0u));
L_0026fd04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027dd20, 88)
extern "C" u32 ui_func_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (!Z) { r1 = _cfg_rd16s((r4 + 0x62u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_0027dd70; }
L_0027dd40:;
    r3 = (r2) + ((r0 << 1u));
    r12 = _cfg_rd16s((r3 + 0x8u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (Z) { goto L_0027dd60; }
    r3 = _cfg_rd16s((r3 + 0xau));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_0027dd64; }
    r0 = (r0) + (0x1u);
L_0027dd60:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0027dd64:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0027dd40; }
L_0027dd70:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027ee10, 92)
extern "C" u32 script_vm_func_0027ee10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4475b8u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ee58; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027ee60; }
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ee60; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ee58; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_0027ee58:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0027ee60:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282df8, 92)
extern "C" u32 ui_func_00282df8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_00282e40; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00282e48; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282e48; }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282e40; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
L_00282e40:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00282e48:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287a68, 76)
extern "C" u32 __h18_lift_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68");
extern "C" u32 __h18_lift_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287aa8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00287aa4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00287aa4; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00287aac; }
    r0 = _cfg_rd16((r0 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287aac; }
L_00287aa4:;
    r0 = 0x0u;
L_00287aa8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00287aac:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002899c4, 84)
extern "C" u32 script_vm_func_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    if (a2 != 0x0u) {
        u32 t1 = script_vm_func_0023df18(a0, a1, 0u, 0u);
    }
    u32 t2 = (a0 & 0x7u);
    u32 t3 = (0x1u << t2);
    u32 t4 = (a0 >> 0x3u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + t4)));
    u32 t6 = (a1 != 0x0u) ? ((t3 | t5)) : (t3);
    u32 t7 = (a1 == 0x0u) ? ((t5 & ~(t6))) : (t6);
    *reinterpret_cast<u8*>((t0 + t4)) = static_cast<u8>(t7);
    return t7;
}

// DECOMP_FUNC(0x0028c13c, 88)
extern "C" u32 camp_func_0028c13c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x434210u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0028c18c; }
L_0028c154:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028c178; }
    r0 = (r0) + (0x20u);
    r1 = 0x1u;
    r0 = camp_func_002bf030(r0, r1, r2, r3);
L_0028c178:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0028c154; }
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x2f5u), r0);
L_0028c18c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028ccb0, 84)
extern "C" u32 __h18_lift_0028ccb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028ccb0");
extern "C" u32 __h18_lift_0028ccb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43e2a8u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = (r0) + (0x90u);
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0028ccf0; }
L_0028ccd4:;
    r2 = (r4) + ((r0 << 1u));
    r2 = _cfg_rd16((r2 + 0x78u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ccf4; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028ccd4; }
L_0028ccf0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0028ccf4:;
    r0 = (r4) + ((r0 << 1u));
    _cfg_wr16((r0 + 0x78u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028cd04, 88)
extern "C" u32 __h18_lift_0028cd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd04");
extern "C" u32 __h18_lift_0028cd04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43e2a8u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = (r0) + (0x90u);
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0028cd44; }
L_0028cd28:;
    r2 = (r4) + ((r0 << 1u));
    r2 = _cfg_rd16((r2 + 0x78u));
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0028cd48; }
    r1 = (r4) + ((r0 << 1u));
    r0 = 0x0u;
    _cfg_wr16((r1 + 0x78u), r0);
L_0028cd44:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0028cd48:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028cd28; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00292bb8, 76)
extern "C" u32 camp_func_00292bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = 0x0u;
L_00292bc4:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00292bf0; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x35u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00292bf0; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00292bf0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00292bc4; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00293ca8, 92)
extern "C" u32 __h18_lift_00293ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293ca8");
extern "C" u32 __h18_lift_00293ca8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x10u));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16((r2 + 0xeu)); }
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00293cfc; }
    r2 = _cfg_rd32((r0 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r3 = 0x2u;
    r12 = (r3) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd16((r0 + r12));
    r1 = _cfg_rd16(r1);
    r3 = 0x4u;
    r0 = (r0) + (r1);
    r0 = (r0) - (0x1u);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r3) + ((r0 << 3u));
    r0 = _cfg_rd32((r2 + r0));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
L_00293cfc:;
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

// DECOMP_FUNC(0x00294054, 88)
extern "C" u32 __h18_lift_00294054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294054");
extern "C" u32 __h18_lift_00294054(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = r1;
    r2 = r1;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0023f518(r0, r1, r2, r3);
    r4 = 0x0u;
L_00294078:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r0 << 4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029409c; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = r6;
    r1 = 0x0u;
    r0 = __h18_call_0023f518(r0, r1, r2, r3);
L_0029409c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00294078; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029411c, 88)
extern "C" u32 __h18_lift_0029411c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029411c");
extern "C" u32 __h18_lift_0029411c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = r1;
    r2 = r1;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r4 = 0x0u;
L_00294140:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r0 << 4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00294164; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = r6;
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
L_00294164:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00294140; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00295eac, 88)
extern "C" u32 script_vm_func_00295eac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a8a08(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = (t1 + a0);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(t2);
    if (static_cast<s32>(a0) > static_cast<s32>(0x0u)) {
        u32 t3 = camp_func_0029c0fc(0x0u, a0, 0u, 0u);
    }
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t5 = (static_cast<s32>(t4) <= static_cast<s32>(0x0u)) ? (0x0u) : (t4);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(t5);
    u32 t6 = (static_cast<s32>(t5) > static_cast<s32>(0x3b9ac9ffu)) ? (0x3b9ac9ffu) : (t5);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(t6);
    return t6;
}

// DECOMP_FUNC(0x00297004, 88)
extern "C" u32 __h18_lift_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004");
extern "C" u32 __h18_lift_00297004(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r4 = r0;
    if (Z || (N != V)) { goto L_00297020; }
    r0 = r1;
    r1 = r4;
    r4 = r0;
L_00297020:;
    r0 = (r1) - (r4);
    r1 = (r0) + (0x1u);
    r0 = 0x4651c0u;
    r2 = 0x41c64e6du;
    r3 = _cfg_rd32(r0);
    r2 = (r3) * (r2);
    r2 = (r2) + (0x3000u);
    r2 = (r2) + (0x39u);
    _cfg_wr32(r0, r2);
    r0 = (r2 >> 16u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r1) + (r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002976ac, 88)
extern "C" u32 __h18_lift_002976ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976ac");
extern "C" u32 __h18_lift_002976ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x43u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (C) { goto L_002976dc; }
    r1 = 0x49382cu;
    r4 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002976e0; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002976e4; }
L_002976dc:;
    r0 = 0x0u;
L_002976e0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002976e4:;
    r0 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = (r4) + (0x8u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029bf90, 92)
extern "C" u32 camp_func_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_0029bfa4:;
    r2 = (r1) + (r0);
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd8s((r2 + 0xf0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029bfd8; }
    r3 = (r2) + ((r2 << 7u));
    r3 = (r3) + ((r2 << 8u));
    r3 = (r1) + ((r3 << 2u));
    r3 = _cfg_rd16((r3 + 0xd6u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_0029bfd8; }
    r0 = r2;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0029bfd8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0029bfa4; }
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a14a0, 72)
extern "C" u32 engine_func_002a14a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = engine_func_002a1578(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    (void)_cfg_sub_f(r1, 0x13800u, N, Z, C, V);
    if (Z) { goto L_002a14bc; }
L_002a14b4:;
    r0 = 0x0u;
    sp += 4u;
    return r0;
L_002a14bc:;
    r0 = (((r0 << 22u)) >= 32u ? 0u : ((r0) << (((r0 << 22u)) & 31u)));
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    r1 = (r0) - (0xc0u);
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    if (C) { r1 = (r0) - (0x140u); }
    if (C) { (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V); }
    if (C) { r0 = (r0) - (0x40u); }
    if (C) { (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V); }
    if (!C) { r0 = 0x1u; }
    if (C) { goto L_002a14b4; }
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a497c, 84)
extern "C" u32 __h18_lift_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c");
extern "C" u32 __h18_lift_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x43u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (C) { goto L_002a49ac; }
    r1 = 0x49382cu;
    r4 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002a49b0; }
    r1 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a49b4; }
L_002a49ac:;
    r0 = 0x0u;
L_002a49b0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002a49b4:;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a8a1c, 60)
extern "C" u32 camp_func_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
    r1 = r0;
L_002a8a30:;
    r3 = (r2) + (r1);
    r3 = (r3) + (0x9000u);
    r3 = _cfg_rd8s((r3 + 0xf0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002a8a54; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (N != V) { goto L_002a8a30; }
L_002a8a54:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac6d0, 92)
extern "C" u32 engine_func_002ac6d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x44535743u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1000000u, N, Z, C, V); }
    if (!Z) { goto L_002ac720; }
    r0 = r1;
    _cfg_wr32(r4, r1);
    r0 = func_0014cfd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac720; }
    r0 = (r0) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002ac720:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002acc58, 64)
extern "C" u32 __h18_lift_002acc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acc58");
extern "C" u32 __h18_lift_002acc58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x80000001u, N, Z, C, V);
    if (Z) { goto L_002acc78; }
    (void)_cfg_sub_f(r1, 0x80000002u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002acc78:;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_lift_002acc58(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae394, 92)
extern "C" u32 script_vm_func_002ae394(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_002ae3a8:;
    r2 = (r1) + ((r0 << 1u));
    r3 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_002ae3c4; }
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x44u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002ae3c4:;
    r2 = _cfg_rd16((r2 + 0x36u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_002ae3dc; }
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x45u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002ae3dc:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ae3a8; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002af894, 60)
extern "C" u32 __h18_lift_002af894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af894");
extern "C" u32 __h18_lift_002af894(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dcb0u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = (r1) + (0x600u);
    r3 = _cfg_rd16s((r2 + 0x4eu));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r1 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002af8c4; }
    r0 = _cfg_rd16s((r2 + 0x50u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { goto L_002af8c8; }
L_002af8c4:;
    r0 = 0x0u;
L_002af8c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b0824, 88)
extern "C" u32 camp_func_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = 0x0u;
    r0 = camp_func_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b0874; }
L_002b083c:;
    /* nop */
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { goto L_002b0878; }
    r4 = (r4) + (0x1u);
    r0 = camp_func_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!Z && (N == V)) { goto L_002b083c; }
L_002b0874:;
    r0 = 0x0u;
L_002b0878:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b2d48, 36)
extern "C" u32 __h18_lift_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48");
extern "C" u32 __h18_lift_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b2d64; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x38u)); }
L_002b2d64:;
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

extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
// DECOMP_FUNC(0x002b5070, 88)
extern "C" u32 __h18_lift_002b5070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b5070");
extern "C" u32 __h18_lift_002b5070(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r1) + (0x3u);
    r4 = (r0) & ~(0x3u);
    r0 = (r3) + (0x3u);
    r6 = (r0) & ~(0x3u);
    r0 = (r4) - (r1);
    r0 = (r2) - (r0);
    r1 = r6;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!C || Z) { goto L_002b50c0; }
L_002b50a4:;
    r2 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32(r4, r2);
    _cfg_wr32(r5, r4);
    r4 = (r4) + (r6);
    if (C && !Z) { goto L_002b50a4; }
L_002b50c0:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x002b6e78, 84)
extern "C" u32 script_vm_func_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = battle_func_002b6e60(r0, r1, r2, r3);
    r1 = (r0) + (0x600u);
    r2 = _cfg_rd16((r1 + 0x8u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_002b6ea8; }
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { goto L_002b6ea4; }
L_002b6ea0:;
    r0 = 0x0u;
L_002b6ea4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002b6ea8:;
    r0 = _cfg_rd16((r1 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r1 + 0xcu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16((r1 + 0xeu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_002b6ea0; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b8a80, 92)
extern "C" u32 battle_func_002b8a80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x447e28u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b8ac8; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b8ad0; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b8ad0; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b8ac8; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_002b8ac8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002b8ad0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bc210, 92)
extern "C" u32 script_vm_func_002bc210(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r4;
    r6 = 0x4c5634u;
L_002bc220:;
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { r0 = ((r4 << 4u)) - (r4); }
    if (C) { r5 = 0x0u; }
    if (!C) { r5 = (r6) + ((r0 << 3u)); }
    r0 = _cfg_rd32((r5 + 0x48u));
    r0 = engine_func_002c1a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_002bc258; }
    r0 = _cfg_rd32((r5 + 0x68u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r5 + 0x68u), r0);
    r5 = (r5 + 0x68u);
    _cfg_wr32((r5 + 0x8u), r7);
L_002bc258:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002bc220; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bc26c, 88)
extern "C" u32 camp_func_002bc26c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r6 = 0x4c5634u;
L_002bc278:;
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { r0 = ((r4 << 4u)) - (r4); }
    if (C) { r5 = 0x0u; }
    if (!C) { r5 = (r6) + ((r0 << 3u)); }
    r0 = _cfg_rd32((r5 + 0x48u));
    r0 = engine_func_002c1a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002bc2ac; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002bc2bc; }
    goto L_002bc2b8;
L_002bc2ac:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002bc278; }
L_002bc2b8:;
    r0 = 0x0u;
L_002bc2bc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c0c04, 88)
extern "C" u32 __h18_lift_002c0c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c04");
extern "C" u32 __h18_lift_002c0c04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0c44; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002c0c40; }
    r1 = (r4 << 1u);
    r1 = (r1) - (0x2u);
    r1 = (r1) + (r5);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x16cu);
L_002c0c40:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002c0c44:;
    r1 = (r4) - (0x1u);
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r1) + (r5);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3968, 60)
extern "C" u32 engine_func_002c3968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20000u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_002c398c; }
    (void)_cfg_sub_f(r0, 0x30000u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002c3988; }
    r0 = engine_func_002b3ca0(r0, r1, r2, r3);
    r0 = 0x1f5fffffu;
L_002c3988:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002c398c:;
    /* nop */
    r0 = engine_func_002b3ca0(r0, r1, r2, r3);
    r0 = 0x1f2fffffu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c39a4, 80)
extern "C" u32 engine_func_002c39a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20000u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_002c39d0; }
    (void)_cfg_sub_f(r0, 0x30000u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002c39cc; }
    r0 = engine_func_002b3ca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1f380000u; }
    if (Z) { r0 = 0x1f300000u; }
L_002c39cc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002c39d0:;
    /* nop */
    r0 = engine_func_002b3ca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1f180000u; }
    if (Z) { r0 = 0x1f000000u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c46e0, 48)
extern "C" u32 ui_func_002c46e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x464a70u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!C || Z) { goto L_002c4708; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_add_f(r2, (r0 << 2u), N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x28u), s[0]); }
L_002c4708:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cb75c, 44)
extern "C" u32 func_002cb75c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (static_cast<s32>(a0) < static_cast<s32>(0x0u)) ? (0x0u) : (a0);
    if (static_cast<s32>(a0) < static_cast<s32>(0x0u)) return t0;
    u32 t1 = (a1 + (a1 << 0x5u));
    u32 t2 = (t1 + (a1 << 0x7u));
    u32 t3 = (0x4d9d88u + (t2 << 0x2u));
    u32 t4 = (t3 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x264u)));
    return t5;
}

// DECOMP_FUNC(0x002cbee0, 88)
extern "C" u32 __h18_lift_002cbee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbee0");
extern "C" u32 __h18_lift_002cbee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[624];
    _cfg_zero_sp(sp_buf, 624u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 624));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x1f0u);
    r2 = 0x0u;
    r1 = sp;
    r0 = __h18_call_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cbf1c; }
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002a882c(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002cbf1c:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d29ac, 72)
extern "C" u32 engine_func_002d29ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (t0 + (t3 << 0x2u));
    u32 t6 = (a0 - t4);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0xd18u)));
    u32 t8 = (0x1u << t6);
    u32 t9 = (a1 != 0x0u) ? ((t7 | t8)) : (t7);
    u32 t10 = (a1 == 0x0u) ? ((t9 & ~(t8))) : (t9);
    *reinterpret_cast<u32*>((t5 + 0xd18u)) = static_cast<u32>(t10);
    return t5;
}

// DECOMP_FUNC(0x002d575c, 36)
extern "C" u32 __h18_lift_002d575c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d575c");
extern "C" u32 __h18_lift_002d575c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d5778; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x40u)); }
L_002d5778:;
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

// DECOMP_FUNC(0x002d6560, 76)
extern "C" u32 engine_func_002d6560(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x1u;
    r6 = 0x0u;
L_002d656c:;
    r0 = r4;
    r0 = func_002e1558(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_002d659c; }
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002d659c; }
    r0 = r5;
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x8cu), r6);
L_002d659c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002d656c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d9150, 80)
extern "C" u32 func_002d9150(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x48u, N, Z, C, V);
    if (N == V) { goto L_002d9198; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002d9198; }
    r1 = 0x43e2a8u;
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = (r2) + (0x88u);
    r0 = (r0) + (r1);
    if (N == V) { r0 = (r0) + (0x24800u); }
    if (N == V) { r0 = (r0) + (0x35cu); }
    if (N != V) { r0 = (r0) + (0x1e000u); }
    if (N != V) { r0 = (r0) + (0xc10u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d9198; }
    r1 = _cfg_rd8(r0);
    r1 = (r1) | (0x4u);
    _cfg_wr8(r0, r1);
L_002d9198:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dacfc, 64)
extern "C" u32 ui_func_002dacfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_002dad08:;
    r1 = r4;
    r0 = 0x37u;
    r0 = script_vm_func_002aeb2c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_002dad08; }
    r0 = 0x37u;
    r0 = engine_func_002aea7c(r0, r1, r2, r3);
    r1 = 0x44dc50u;
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dca04, 60)
extern "C" u32 func_002dca04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = _cfg_rd16((r0 + 0x2u));
    r0 = camp_func_00257744(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r4 + 0x2u));
    r0 = camp_func_00257744(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x32u));
    r1 = _cfg_rd16((r5 + 0x32u));
    r0 = (r0) - (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002df7b0, 72)
extern "C" u32 engine_func_002df7b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (t0 + (t3 << 0x2u));
    u32 t6 = (a0 - t4);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0x744u)));
    u32 t8 = (0x1u << t6);
    u32 t9 = (a1 != 0x0u) ? ((t7 | t8)) : (t7);
    u32 t10 = (a1 == 0x0u) ? ((t9 & ~(t8))) : (t9);
    *reinterpret_cast<u32*>((t5 + 0x744u)) = static_cast<u32>(t10);
    return t5;
}

// DECOMP_FUNC(0x002e0020, 76)
extern "C" u32 script_vm_func_002e0020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447e40u;
    r0 = 0x0u;
    r3 = r0;
L_002e002c:;
    r12 = (r0) + ((r0 << 1u));
    r2 = _cfg_rd32(r1);
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    r2 = (r2) + ((r12 << 4u));
    r2 = (r2) + (0x2800u);
    r2 = (r2) + (0x44u);
    _cfg_wr8(r2, r3);
    r2 = _cfg_rd32(r1);
    r2 = (r2) + ((r12 << 4u));
    r2 = (r2) + (0x2800u);
    r2 = (r2) + (0x74u);
    _cfg_wr8(r2, r3);
    if (N != V) { goto L_002e002c; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1180, 60)
extern "C" u32 __h18_lift_002e1180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e1180");
extern "C" u32 __h18_lift_002e1180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002e11b0; }
    r0 = _cfg_rd32((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e11b0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x15555cu; }
    if (!Z) { r1 = 0x151404u; }
    r2 = 0x1u;
    _cfg_wr8((r0 + 0x58u), r2);
    _cfg_wr32((r0 + 0x4cu), r1);
L_002e11b0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e13e4, 88)
extern "C" u32 __h18_lift_002e13e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e13e4");
extern "C" u32 __h18_lift_002e13e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[624];
    _cfg_zero_sp(sp_buf, 624u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 624));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x1f0u);
    r2 = 0x2u;
    r1 = sp;
    r0 = __h18_call_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1420; }
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002a882c(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002e1420:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e708c, 52)
extern "C" u32 engine_func_002e708c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = (r0) + (0x21u);
    r0 = engine_func_002bf86c(r0, r1, r2, r3);
    r0 = r5;
    r0 = engine_func_002c3290(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r0 = 0x4724ccu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e8510, 72)
extern "C" u32 engine_func_002e8510(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (t0 + (t3 << 0x2u));
    u32 t6 = (a0 - t4);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0x750u)));
    u32 t8 = (0x1u << t6);
    u32 t9 = (a1 != 0x0u) ? ((t7 | t8)) : (t7);
    u32 t10 = (a1 == 0x0u) ? ((t9 & ~(t8))) : (t9);
    *reinterpret_cast<u32*>((t5 + 0x750u)) = static_cast<u32>(t10);
    return t5;
}

// DECOMP_FUNC(0x002eeeec, 88)
extern "C" u32 __h18_lift_002eeeec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002eeeec");
extern "C" u32 __h18_lift_002eeeec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = 0x49f91cu;
    r0 = _cfg_rd32((r4 + 0x248u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eef1c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x248u), r5); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r4 + 0x24cu), r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002eef1c:;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { _cfg_wr8((r4 + 0x24cu), r0); }
    if (!Z) { _cfg_wr8((r4 + 0x24cu), r5); }
    _cfg_wr32((r4 + 0x248u), r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f1160, 64)
extern "C" u32 battle_func_002f1160(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x435d18u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd8((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_002f118c; }
    r0 = 0x0u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002f118c:;
    r0 = 0x1u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
// DECOMP_FUNC(0x002f12a8, 68)
extern "C" u32 __h18_lift_002f12a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f12a8");
extern "C" u32 __h18_lift_002f12a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x1u;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_002f12e0; }
    r4 = (r4) + (0x1fc0u);
    r2 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32(r4);
    r0 = (r2) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd16((r0 + 0xceu));
L_002f12e0:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x002f3604, 72)
extern "C" u32 script_vm_func_002f3604(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (t0 + (t3 << 0x2u));
    u32 t6 = (a0 - t4);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0xc98u)));
    u32 t8 = (0x1u << t6);
    u32 t9 = (a1 != 0x0u) ? ((t7 | t8)) : (t7);
    u32 t10 = (a1 == 0x0u) ? ((t9 & ~(t8))) : (t9);
    *reinterpret_cast<u32*>((t5 + 0xc98u)) = static_cast<u32>(t10);
    return t5;
}

// DECOMP_FUNC(0x002f5070, 36)
extern "C" u32 __h18_lift_002f5070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5070");
extern "C" u32 __h18_lift_002f5070(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f508c; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x48u)); }
L_002f508c:;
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

// DECOMP_FUNC(0x002f5b2c, 44)
extern "C" uint32_t func_002f5b2c(uint32_t index) {
    const uint32_t manager = *reinterpret_cast<volatile const uint32_t*>(0x0043DA2Cu);
    if (manager == 0 || index >= 6) return 0;
    const auto* const field = reinterpret_cast<volatile const uint8_t*>(manager + index * 4u + 0x494u);
    return *field;
}

// DECOMP_FUNC(0x002f5e20, 72)
extern "C" u32 battle_func_002f5e20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = 0x79fu;
    r6 = (r4) + (0x63u);
L_002f5e30:;
    r0 = r4;
    r0 = battle_func_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!C || Z) { goto L_002f5e30; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f5e68, 56)
extern "C" u32 camp_func_002f5e68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a0fac(a0, a1, a2, a3);
    u32 t1 = (a0 & 0x7u);
    u32 t2 = (0x1u << t1);
    u32 t3 = (t0 + (a0 >> 0x3u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x44u)));
    u32 t5 = (a1 != 0x0u) ? ((t2 | t4)) : (t2);
    u32 t6 = (a1 == 0x0u) ? ((t4 & ~(t5))) : (t5);
    *reinterpret_cast<u8*>((t3 + 0x44u)) = static_cast<u8>(t6);
    return t3;
}

// DECOMP_FUNC(0x002f707c, 68)
extern "C" u32 battle_func_002f707c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43427cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x20u));
    r0 = battle_func_00247170(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f70ac; }
    r0 = 0x1u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002f70ac:;
    r0 = 0x0u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fb090, 72)
extern "C" u32 script_vm_func_002fb090(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (t0 + (t3 << 0x2u));
    u32 t6 = (a0 - t4);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0xe58u)));
    u32 t8 = (0x1u << t6);
    u32 t9 = (a1 != 0x0u) ? ((t7 | t8)) : (t7);
    u32 t10 = (a1 == 0x0u) ? ((t9 & ~(t8))) : (t9);
    *reinterpret_cast<u32*>((t5 + 0xe58u)) = static_cast<u32>(t10);
    return t5;
}

// DECOMP_FUNC(0x002fdebc, 60)
extern "C" u32 func_002fdebc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433278u));
    u32 t1 = (t0 - a0);
    u32 t2 = (t1 - 0x1u);
    u32 t3 = (static_cast<s32>(t2) < static_cast<s32>(0x0u)) ? (0x0u) : (a0);
    if (static_cast<s32>(t2) < static_cast<s32>(0x0u)) return t3;
    u32 t4 = (t3 + (t3 << 0x3u));
    u32 t5 = (t4 + (t3 << 0x5u));
    u32 t6 = (0x478000u + (t5 << 0x3u));
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x24u)));
    return t7;
}

// DECOMP_FUNC(0x002ff28c, 84)
extern "C" u32 __h18_lift_002ff28c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ff28c");
extern "C" u32 __h18_lift_002ff28c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff2d0; }
    r0 = (r0) + (0x100u);
    r1 = 0x1u;
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_002ff2d0; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002ff2d0:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
