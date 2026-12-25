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
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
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

extern "C" u32 __h18_call_0023a24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a24c"); // 0x0023a24c



extern "C" u32 __h18_call_001476d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001476d8"); // 0x001476d8
extern "C" u32 __h18_call_00155c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155c48"); // 0x00155c48
extern "C" u32 __h18_call_00263408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_00263408"); // 0x00263408
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0144"); // 0x002c0144
extern "C" u32 __h18_call_00357c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00357c48"); // 0x00357c48
extern "C" u32 __h18_call_0035a784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a784"); // 0x0035a784
extern "C" u32 __h18_call_0035ab1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ab1c"); // 0x0035ab1c


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002544e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002544e4
extern "C" u32 camp_func_002b492c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b492c
extern "C" u32 camp_func_0033d164(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033d164
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdbcc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_0011d1c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011d1c0
extern "C" u32 func_00128bfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128bfc
extern "C" u32 func_001483f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001483f4
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_00307964(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00307964
extern "C" u32 func_0036a54c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a54c
extern "C" u32 func_0037b9d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037b9d4
extern "C" u32 script_vm_func_0029117c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029117c
extern "C" u32 script_vm_func_002912f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002912f4
extern "C" u32 script_vm_func_0029c650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c650
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 ui_func_00126920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126920
extern "C" u32 ui_func_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00254ff0
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94


extern "C" void func_001476d8();
extern "C" void func_00155c48();
extern "C" void camp_func_002c0144();
extern "C" void func_0023a24c();
extern "C" void AsdListBox_func_00263408();
extern "C" void camp_func_002b9364();
extern "C" void engine_func_00357c48();
extern "C" void func_0035a784();
extern "C" void func_0035ab1c();

// DECOMP_FUNC(0x003e5fa4, 16)
extern "C" u32 func_003e5fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0036a54c(a1, a1, a2, a3);
    return t0;
}

// DECOMP_FUNC(0x00110044, 20)
extern "C" u32 func_00110044(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0011d1c0(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x1u) ? (0x0u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0011b374, 20)
extern "C" u32 script_vm_func_0011b374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0xb8u)) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0011c5cc, 20)
extern "C" u32 func_0011c5cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00128bfc(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00126094, 20)
extern "C" u32 ui_func_00126094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x8cu)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x00126330, 20)
extern "C" u32 ui_func_00126330(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x94u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x0013c0f0, 20)
extern "C" u32 func_0013c0f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_001483f4(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00142928, 20)
extern "C" u32 __h18_lift_00142928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00142928");
extern "C" u32 __h18_lift_00142928(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x1u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_001476d8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153990, 20)
extern "C" u32 __h18_lift_00153990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153990");
extern "C" u32 __h18_lift_00153990(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x3u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00155c48(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c34cc, 20)
extern "C" u32 script_vm_func_001c34cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0029c650(0xfu, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0022a4d8, 20)
extern "C" u32 battle_func_0022a4d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00254ff0(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x20cu)) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0022a5f8, 20)
extern "C" u32 battle_func_0022a5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00254ff0(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x208u)) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002315b4, 20)
extern "C" u32 __h18_lift_002315b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002315b4");
extern "C" u32 __h18_lift_002315b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x1u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002c0144(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a390, 20)
extern "C" u32 __h18_lift_0023a390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a390");
extern "C" u32 __h18_lift_0023a390(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0023a24c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024bd4c, 20)
extern "C" u32 script_vm_func_0024bd4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f800u);
    u32 t2 = (t1 + 0x72u);
    return t2;
}

// DECOMP_FUNC(0x0025c7c4, 20)
extern "C" u32 __h18_lift_0025c7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c7c4");
extern "C" u32 __h18_lift_0025c7c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00263408(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00263720, 20)
extern "C" u32 engine_func_00263720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002912f4(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x0026e8fc, 20)
extern "C" u32 engine_func_0026e8fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x31u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x0026fca0, 20)
extern "C" u32 script_vm_func_0026fca0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x18u)) = static_cast<u32>(a0);
    return t0;
}

// DECOMP_FUNC(0x0027d81c, 20)
extern "C" u32 script_vm_func_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x3u)) = static_cast<u8>(a0);
    return t0;
}

// DECOMP_FUNC(0x0027db24, 20)
extern "C" u32 script_vm_func_0027db24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    *reinterpret_cast<u16*>((t0 + 0x20u)) = static_cast<u16>(a0);
    return t0;
}

// DECOMP_FUNC(0x00287afc, 20)
extern "C" u32 script_vm_func_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x6u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002897fc, 20)
extern "C" u32 script_vm_func_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x384u);
    return t2;
}

// DECOMP_FUNC(0x00290694, 20)
extern "C" u32 script_vm_func_00290694(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x800u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x40u)));
    return t2;
}

// DECOMP_FUNC(0x00290a38, 20)
extern "C" u32 camp_func_00290a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002544e4(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + (a0 << 0x2u))));
    return t1;
}

// DECOMP_FUNC(0x002ae650, 20)
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002b492c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x8u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002b74a0, 20)
extern "C" u32 ui_func_002b74a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x31u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x002d8590, 20)
extern "C" u32 ui_func_002d8590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x16u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x002ef21c, 20)
extern "C" u32 script_vm_func_002ef21c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0029117c(0x1eu, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002fdfa4, 20)
extern "C" u32 script_vm_func_002fdfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x38u)) = static_cast<u32>(a1);
    return t0;
}

// DECOMP_FUNC(0x00317f20, 20)
extern "C" u32 battle_func_00317f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_0028df54(0x0u, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0031c198, 20)
extern "C" u32 func_0031c198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00126920(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0031ec9c, 20)
extern "C" u32 func_0031ec9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00307964(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0033c2f4, 20)
extern "C" u32 __h18_lift_0033c2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c2f4");
extern "C" u32 __h18_lift_0033c2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2au));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033d618, 20)
extern "C" u32 battle_func_0033d618(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0033d164(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00343d80, 20)
extern "C" u32 engine_func_00343d80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x10u)) = static_cast<u8>(0x1u);
    return t0;
}

// DECOMP_FUNC(0x00357c34, 20)
extern "C" u32 __h18_lift_00357c34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357c34");
extern "C" u32 __h18_lift_00357c34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x1u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00357c48(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a614, 20)
extern "C" u32 __h18_lift_0035a614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a614");
extern "C" u32 __h18_lift_0035a614(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_0035a784(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a628, 20)
extern "C" u32 __h18_lift_0035a628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a628");
extern "C" u32 __h18_lift_0035a628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_0035ab1c(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376b84, 20)
extern "C" u32 func_00376b84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bdbcc(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00377624, 20)
extern "C" u32 func_00377624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0xcu);
    u32 t1 = func_0037b9d4(t0, a1, a2, a3);
    u32 t2 = (t1 - 0xcu);
    return t2;
}
