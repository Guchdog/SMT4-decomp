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

extern "C" u32 __h18_call_0035a6f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a6f8"); // 0x0035a6f8
extern "C" u32 __h18_call_0035a63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a63c"); // 0x0035a63c
extern "C" u32 __h18_call_0035a664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a664"); // 0x0035a664


extern "C" u32 __h18_call_002acc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acc58"); // 0x002acc58


extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_00379ad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379ad0"); // 0x00379ad0


extern "C" u32 __h18_call_00235a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a4c"); // 0x00235a4c
extern "C" u32 __h18_call_002a2224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2224"); // 0x002a2224
extern "C" u32 __h18_call_002ac6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac6d0"); // 0x002ac6d0
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_00379828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379828"); // 0x00379828
extern "C" u32 __h18_call_00379e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379e08"); // 0x00379e08
extern "C" u32 __h18_call_00379e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379e28"); // 0x00379e28
extern "C" u32 __h18_call_00379ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379ea0"); // 0x00379ea0
extern "C" u32 __h18_call_0037b384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b384"); // 0x0037b384
extern "C" u32 __h18_call_0037fce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fce8"); // 0x0037fce8
extern "C" u32 __h18_call_0037ffec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ffec"); // 0x0037ffec
extern "C" u32 __h18_call_003e66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e66ec"); // 0x003e66ec
extern "C" u32 __h18_call_003e6f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6f4c"); // 0x003e6f4c


extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420"); // 0x00236420
extern "C" u32 __h18_call_00236454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236454"); // 0x00236454
extern "C" u32 __h18_call_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364b0"); // 0x002364b0
extern "C" u32 __h18_call_002364e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364e8"); // 0x002364e8



extern "C" u32 __h18_call_00150db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00150db8"); // 0x00150db8
extern "C" u32 __h18_call_00235df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235df8"); // 0x00235df8
extern "C" u32 __h18_call_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18"); // 0x00238e18
extern "C" u32 __h18_call_00238ed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00238ed4"); // 0x00238ed4
extern "C" u32 __h18_call_002390e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390e4"); // 0x002390e4
extern "C" u32 __h18_call_002396f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002396f8"); // 0x002396f8
extern "C" u32 __h18_call_00239b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239b84"); // 0x00239b84
extern "C" u32 __h18_call_00239bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00239bec"); // 0x00239bec
extern "C" u32 __h18_call_0023a3dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a3dc"); // 0x0023a3dc
extern "C" u32 __h18_call_0024f07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f07c"); // 0x0024f07c
extern "C" u32 __h18_call_00263720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263720"); // 0x00263720
extern "C" u32 __h18_call_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a49d0"); // 0x002a49d0
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002b539c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b539c"); // 0x002b539c
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_003579fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003579fc"); // 0x003579fc
extern "C" u32 __h18_call_00358f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358f44"); // 0x00358f44
extern "C" u32 __h18_call_00359020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359020"); // 0x00359020
extern "C" u32 __h18_call_00359184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359184"); // 0x00359184
extern "C" u32 __h18_call_00359220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359220"); // 0x00359220
extern "C" u32 __h18_call_00359b3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359b3c"); // 0x00359b3c
extern "C" u32 __h18_call_00359b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359b94"); // 0x00359b94
extern "C" u32 __h18_call_0035a09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a09c"); // 0x0035a09c
extern "C" u32 __h18_call_00379da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379da4"); // 0x00379da4
extern "C" u32 __h18_call_0037a8d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037a8d8"); // 0x0037a8d8
extern "C" u32 __h18_call_0037b9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b9d4"); // 0x0037b9d4
extern "C" u32 __h18_call_0037bc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bc74"); // 0x0037bc74
extern "C" u32 __h18_call_0037e018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e018"); // 0x0037e018
extern "C" u32 __h18_call_0037fbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fbb8"); // 0x0037fbb8
extern "C" u32 __h18_call_003e876c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e876c"); // 0x003e876c
extern "C" u32 __h18_call_003e87d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e87d4"); // 0x003e87d4


extern "C" u32 func_0037d814(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037d814
extern "C" u32 func_0037f398(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037f398
extern "C" u32 func_003e68fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e68fc


extern "C" u32 func_002a0fc4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0fc4
extern "C" u32 ui_func_0037b6c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037b6c0


extern "C" void camp_func_002bb490();
extern "C" void engine_func_00238ed4();
extern "C" void engine_func_002390e4();
extern "C" void engine_func_00239bec();
extern "C" void engine_func_0023a3dc();
extern "C" void engine_func_0024f07c();
extern "C" void engine_func_00263720();
extern "C" void engine_func_002ac6d0();
extern "C" u32 engine_func_002b5124(void*, void*);
extern "C" void engine_func_002b5148();
extern "C" void engine_func_002bb218();
extern "C" void engine_func_002c3290();
extern "C" void engine_func_002c3a24();
extern "C" void engine_func_002c3aa8();
extern "C" void engine_func_002c3b48();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_003579fc();
extern "C" void engine_func_0035a664();
extern "C" void engine_func_0037a8d8();
extern "C" void engine_func_003e66ec();
extern "C" void func_00235a4c();
extern "C" void func_00235df8();
extern "C" void func_00236420();
extern "C" void func_00236454();
extern "C" void func_002364b0();
extern "C" void func_002364e8();
extern "C" void func_002396f8();
extern "C" void func_00239b84();
extern "C" void func_002a2224();
extern "C" void func_002a49d0();
extern "C" void func_002acc58();
extern "C" void func_002b539c();
extern "C" void func_00359020();
extern "C" void func_00359184();
extern "C" void func_00359220();
extern "C" void func_00359b3c();
extern "C" void func_00359b94();
extern "C" void func_0035a09c();
extern "C" void func_0035a63c();
extern "C" void func_0035a6f8();
extern "C" void func_00379828();
extern "C" void func_00379ad0();
extern "C" void func_00379da4();
extern "C" void func_00379e08();
extern "C" void func_00379e28();
extern "C" void func_0037b384();
extern "C" void func_0037b9d4();
extern "C" void func_0037bc74();
extern "C" void func_0037e018();
extern "C" void func_0037fbb8();
extern "C" void func_0037fce8();
extern "C" void func_0037ffec();
extern "C" void func_003e6f4c();
extern "C" void func_003e876c();
extern "C" void func_003e87d4();
extern "C" void script_vm_func_002b5b44();
extern "C" void ui_func_00150db8();
extern "C" void ui_func_00238e18();
extern "C" u32 ui_func_002adb40(void* destination, const void* source);
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);

// DECOMP_FUNC(0x00357ac8, 100)
extern "C" u32 __h18_lift_00357ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357ac8");
extern "C" u32 __h18_lift_00357ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x4656cau;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357b20; }
    r0 = _cfg_rd8((r5 + 0x1u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357b04; }
    r0 = __h18_call_0023a3dc(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { _cfg_wr8((r5 + 0x2u), r6); }
    if (Z) { _cfg_wr8((r5 + 0x1u), r6); }
    if (!Z) { goto L_00357b24; }
L_00357b04:;
    /* nop */
    r0 = __h18_call_00359184(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (!Z) { goto L_00357b24; }
    r0 = __h18_call_00358f44(r0, r1, r2, r3);
    _cfg_wr8(r5, r6);
L_00357b20:;
    r0 = r4;
L_00357b24:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358224, 144)
extern "C" u32 __h18_lift_00358224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358224");
extern "C" u32 __h18_lift_00358224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r7 = r1;
    r1 = (sp) + (0x34u);
    r10 = _cfg_rd32((sp + 0x30u));
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    }
    r8 = r2;
    r9 = r3;
    r3 = r10;
    r2 = r9;
    r1 = r8;
    r0 = r7;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = __h18_call_00359020(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = r0;
    if (!N) { goto L_003582a4; }
    r1 = 0xc8a10bf0u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_003582a4; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r1 = 0x4656d0u;
    r0 = 0x1u;
    r3 = r10;
    r2 = r9;
    _cfg_wr8((r1 + 0x1u), r0);
    r1 = r8;
    r0 = r7;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = __h18_call_00359020(r0, r1, r2, r3);
L_003582a4:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x00358bec, 144)
extern "C" u32 __h18_lift_00358bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358bec");
extern "C" u32 __h18_lift_00358bec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r7 = r1;
    r1 = (sp) + (0x34u);
    r10 = _cfg_rd32((sp + 0x30u));
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    }
    r8 = r2;
    r9 = r3;
    r3 = r10;
    r2 = r9;
    r1 = r8;
    r0 = r7;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = __h18_call_00359220(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = r0;
    if (!N) { goto L_00358c6c; }
    r1 = 0xc8a10bf0u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00358c6c; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r1 = 0x4656d0u;
    r0 = 0x1u;
    r3 = r10;
    r2 = r9;
    _cfg_wr8((r1 + 0x1u), r0);
    r1 = r8;
    r0 = r7;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = __h18_call_00359220(r0, r1, r2, r3);
L_00358c6c:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x00358c7c, 132)
extern "C" u32 __h18_lift_00358c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358c7c");
extern "C" u32 __h18_lift_00358c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r4 = _cfg_rd32((sp + 0x24u));
    r8 = _cfg_rd32((sp + 0x20u));
    r2 = r7;
    r1 = r6;
    r3 = r8;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00359b3c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = r0;
    if (!N) { goto L_00358cf4; }
    r1 = 0xc8a10bf0u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00358cf4; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r1 = 0x4656d0u;
    r0 = 0x1u;
    r3 = r8;
    r2 = r7;
    _cfg_wr8((r1 + 0x1u), r0);
    r1 = r6;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00359b3c(r0, r1, r2, r3);
L_00358cf4:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358d00, 120)
extern "C" u32 __h18_lift_00358d00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358d00");
extern "C" u32 __h18_lift_00358d00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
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
    r4 = r1;
    r5 = r2;
    r7 = _cfg_rd32((sp + 0x18u));
    r6 = r3;
    r2 = r6;
    r3 = r7;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00359b94(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = r0;
    if (!N) { goto L_00358d6c; }
    r1 = 0xc8a10bf0u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00358d6c; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r1 = 0x4656d0u;
    r0 = 0x1u;
    r3 = r7;
    r2 = r6;
    _cfg_wr8((r1 + 0x1u), r0);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00359b94(r0, r1, r2, r3);
L_00358d6c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358d78, 188)
extern "C" u32 __h18_lift_00358d78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00358d78");
extern "C" u32 __h18_lift_00358d78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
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
    r4 = r0;
    r7 = 0x0u;
    r5 = 0x4656d0u;
    _cfg_wr32((r0 + 0x4u), r7);
    r8 = r7;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358da8; }
    r0 = r4;
    r1 = 0x0u;
    r0 = __h18_call_002390e4(r0, r1, r2, r3);
L_00358da8:;
    r6 = 0x4e62b4u;
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358dcc; }
    r0 = _cfg_rd32((r4 + 0x3a8u));
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x3u), r8);
L_00358dcc:;
    r0 = r6;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r6 = 0x4e62b4u;
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358df8; }
    r0 = _cfg_rd32((r4 + 0x558u));
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x4u), r8);
L_00358df8:;
    r0 = r6;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358e18; }
    r0 = 0x0u;
    r0 = __h18_call_0024f07c(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x1u), r8);
L_00358e18:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r7;
    if (!Z) { _cfg_wr8((r4 + 0x8u), r8); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358e34, 216)
extern "C" u32 __h18_lift_00358e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00358e34");
extern "C" u32 __h18_lift_00358e34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r3 = 0x420a9cu;
    r2 = 0x4656d0u;
    r5 = 0x0u;
    _cfg_wr32(r4, r3);
    _cfg_wr8((r4 + 0x8u), r5);
    _cfg_wr8((r2 + 0x3u), r5);
    _cfg_wr8((r2 + 0x4u), r5);
    _cfg_wr8((r4 + 0xau), r5);
    _cfg_wr8((r4 + 0xbu), r5);
    _cfg_wr32((r4 + 0x87cu), r5);
    _cfg_wr32((r4 + 0x880u), r5);
    _cfg_wr32((r4 + 0x884u), r5);
    _cfg_wr32((r4 + 0x888u), r5);
    _cfg_wr32((r4 + 0x88cu), r5);
    _cfg_wr32((r4 + 0x890u), r5);
    r0 = (r0) + (0x800u);
    _cfg_wr32((r4 + 0x894u), r5);
    _cfg_wr32((r4 + 0x898u), r5);
    _cfg_wr32((r0 + 0x9cu), r5);
    _cfg_wr32((r0 + 0xa0u), r5);
    _cfg_wr32((r0 + 0xa4u), r5);
    _cfg_wr32((r0 + 0xa8u), r5);
    _cfg_wr32((r0 + 0xacu), r5);
    _cfg_wr32((r0 + 0xb0u), r5);
    _cfg_wr32((r0 + 0xb4u), r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0xb8u), r5);
    if (!Z) { goto L_00358ef4; }
    r0 = 0x6262u;
    r1 = 0x1fcu;
    r12 = 0x6767u;
    r2 = 0x3acu;
    r3 = (r1) + (0x360u);
    _cfg_wr16((r1 + r4), r0);
    _cfg_wr16((r2 + r4), r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr16((r3 + r4), r12);
    if (!Z) { goto L_00358ef4; }
    _cfg_wr32((r4 + 0x4u), r5);
    r0 = __h18_call_003579fc(r0, r1, r2, r3);
    r0 = __h18_call_00239bec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (!Z) { _cfg_wr8((r4 + 0x9u), r0); }
    if (Z) { _cfg_wr8((r4 + 0x9u), r5); }
    _cfg_wr8((r4 + 0x8u), r0);
L_00358ef4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358f34, 16)
extern "C" void func_00358f34(u32 val) {
    *reinterpret_cast<u32*>(0x472a38u + 0x4u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x00358f44, 96)
extern "C" u32 func_00358f44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x472a38u));
    if (t0 == 0x0u) return t0;
    u32 t1 = (a1 << 0x10u);
    u32 t2 = (a1 << 0x8u);
    *reinterpret_cast<u32*>((0x4eabc0u + 0x4u)) = static_cast<u32>(0x0u);
    u32 t3 = (t1 >> 0x18u);
    *reinterpret_cast<u8*>((0x4eabc0u + 0x8u)) = static_cast<u8>(a1);
    u32 t4 = static_cast<u32>(static_cast<s32>(t2) >> (0x18u));
    *reinterpret_cast<u8*>((0x4eabc0u + 0x9u)) = static_cast<u8>(t3);
    *reinterpret_cast<u8*>((0x4eabc0u + 0xau)) = static_cast<u8>(t4);
    u32 t5 = (0x4eabc0u - 0x64u);
    u32 t6 = (~(0x0u));
    *reinterpret_cast<u32*>((t5 + 0x60u)) = static_cast<u32>(t6);
    u32 t7 = func_002a0fc4(t5, t6, t3, t4);
    *reinterpret_cast<u32*>((0x472a38u + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(0x472a38u) = static_cast<u8>(0x0u);
    return t7;
}

// DECOMP_FUNC(0x003591a8, 60)
extern "C" u32 __h18_lift_003591a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003591a8");
extern "C" u32 __h18_lift_003591a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x473848u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003591d4; }
L_003591bc:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003591bc; }
L_003591d4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003592c4, 128)
extern "C" u32 __h18_lift_003592c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003592c4");
extern "C" u32 __h18_lift_003592c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((sp + 0x28u));
    r4 = _cfg_get_tls();
    r6 = 0x30104u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = 0xau;
    _cfg_wr32((r4 + 0xcu), r3);
    r0 = (r0) | ((r3 << 4u));
    _cfg_wr32((r4 + 0x10u), r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0xcu;
    r6 = (r4) + (0x1cu);
    r0 = (r0) | ((r1 << 4u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00359334; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00359334:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359344, 60)
extern "C" u32 __h18_lift_00359344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359344");
extern "C" u32 __h18_lift_00359344(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0xe0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00359378; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00359378:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359380, 112)
extern "C" u32 __h18_lift_00359380(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359380");
extern "C" u32 __h18_lift_00359380(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (sp) + (0x10u);
    r5 = r2;
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x120104u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0xcu);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x20u;
    lr = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x14u), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = 0xcu;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x473848u;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003593e4; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_003593e4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003593f0, 88)
extern "C" u32 __h18_lift_003593f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003593f0");
extern "C" u32 __h18_lift_003593f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_get_tls();
    r5 = 0x110104u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = 0x20u;
    _cfg_wr32((r4 + 0x14u), r2);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x473848u;
    r2 = 0xau;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359448, 128)
extern "C" u32 __h18_lift_00359448(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359448");
extern "C" u32 __h18_lift_00359448(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x70106u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = 0xau;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = (r0) | ((r5 << 4u));
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x20au;
    r6 = (r4) + (0x1cu);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0xeu;
    r6 = (r4) + (0x24u);
    r0 = (r0) | ((r3 << 4u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003594c8, 60)
extern "C" u32 __h18_lift_003594c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003594c8");
extern "C" u32 __h18_lift_003594c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x100000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003594fc; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_003594fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359504, 80)
extern "C" u32 __h18_lift_00359504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359504");
extern "C" u32 __h18_lift_00359504(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3;
    r4 = _cfg_get_tls();
    r3 = 0x100c2u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00359548; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00359548:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359554, 56)
extern "C" u32 __h18_lift_00359554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359554");
extern "C" u32 __h18_lift_00359554(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0xc0040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035958c, 56)
extern "C" u32 __h18_lift_0035958c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035958c");
extern "C" u32 __h18_lift_0035958c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0xb0040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003595c4, 92)
extern "C" u32 __h18_lift_003595c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003595c4");
extern "C" u32 __h18_lift_003595c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r2 = _cfg_rd32((sp + 0x18u));
    r4 = _cfg_get_tls();
    r12 = 0x80102u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    r12 = (r4) + (0x14u);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd8((sp + 0x8u));
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = 0xau;
    r0 = (r0) | ((r2 << 4u));
    _cfg_wr32((r4 + 0x10u), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359620, 72)
extern "C" u32 __h18_lift_00359620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359620");
extern "C" u32 __h18_lift_00359620(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r12 = 0x900c2u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0xau;
    r0 = (r0) | ((r2 << 4u));
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x473848u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359668, 92)
extern "C" u32 __h18_lift_00359668(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359668");
extern "C" u32 __h18_lift_00359668(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_get_tls();
    r5 = 0xa00c4u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = 0xau;
    r2 = (r2) | ((r12 << 4u));
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = 0x473848u;
    r2 = 0xcu;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035973c, 128)
extern "C" u32 __h18_lift_0035973c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0035973c");
extern "C" u32 __h18_lift_0035973c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((sp + 0x28u));
    r4 = _cfg_get_tls();
    r6 = 0x30104u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = 0xau;
    _cfg_wr32((r4 + 0xcu), r3);
    r0 = (r0) | ((r3 << 4u));
    _cfg_wr32((r4 + 0x10u), r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0xcu;
    r6 = (r4) + (0x1cu);
    r0 = (r0) | ((r1 << 4u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003597ac; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_003597ac:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003597bc, 60)
extern "C" u32 __h18_lift_003597bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003597bc");
extern "C" u32 __h18_lift_003597bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0xe0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003597f0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_003597f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003597f8, 112)
extern "C" u32 __h18_lift_003597f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003597f8");
extern "C" u32 __h18_lift_003597f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (sp) + (0x10u);
    r5 = r2;
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x120104u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0xcu);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x20u;
    lr = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x14u), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = 0xcu;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x47384cu;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035985c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035985c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359868, 88)
extern "C" u32 __h18_lift_00359868(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359868");
extern "C" u32 __h18_lift_00359868(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_get_tls();
    r5 = 0x110104u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = 0x20u;
    _cfg_wr32((r4 + 0x14u), r2);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x47384cu;
    r2 = 0xau;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003598c0, 128)
extern "C" u32 __h18_lift_003598c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003598c0");
extern "C" u32 __h18_lift_003598c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x70106u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = 0xau;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = (r0) | ((r5 << 4u));
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x20au;
    r6 = (r4) + (0x1cu);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0xeu;
    r6 = (r4) + (0x24u);
    r0 = (r0) | ((r3 << 4u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359940, 60)
extern "C" u32 __h18_lift_00359940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359940");
extern "C" u32 __h18_lift_00359940(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x100000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00359974; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00359974:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035997c, 80)
extern "C" u32 __h18_lift_0035997c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035997c");
extern "C" u32 __h18_lift_0035997c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3;
    r4 = _cfg_get_tls();
    r3 = 0x100c2u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003599c0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_003599c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003599cc, 56)
extern "C" u32 __h18_lift_003599cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003599cc");
extern "C" u32 __h18_lift_003599cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0xc0040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359a04, 56)
extern "C" u32 __h18_lift_00359a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359a04");
extern "C" u32 __h18_lift_00359a04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0xb0040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359a3c, 92)
extern "C" u32 __h18_lift_00359a3c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359a3c");
extern "C" u32 __h18_lift_00359a3c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r2 = _cfg_rd32((sp + 0x18u));
    r4 = _cfg_get_tls();
    r12 = 0x80102u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    r12 = (r4) + (0x14u);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd8((sp + 0x8u));
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = 0xau;
    r0 = (r0) | ((r2 << 4u));
    _cfg_wr32((r4 + 0x10u), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359a98, 72)
extern "C" u32 __h18_lift_00359a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359a98");
extern "C" u32 __h18_lift_00359a98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r12 = 0x900c2u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0xau;
    r0 = (r0) | ((r2 << 4u));
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x47384cu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359ae0, 92)
extern "C" u32 __h18_lift_00359ae0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359ae0");
extern "C" u32 __h18_lift_00359ae0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_get_tls();
    r5 = 0xa00c4u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = 0xau;
    r2 = (r2) | ((r12 << 4u));
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = 0x47384cu;
    r2 = 0xcu;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359c9c, 240)
extern "C" u32 __h18_lift_00359c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00359c9c");
extern "C" u32 __h18_lift_00359c9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x1cu);
    r4 = r0;
    r7 = r1;
    r8 = r2;
    r9 = r3;
    r0 = sp;
    r0 = __h18_call_00263720(r0, r1, r2, r3);
    r6 = (sp) + (0x8u);
    r5 = sp;
    r1 = (r4) + (0x20u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    r1 = (r4) + (0x20u);
    r0 = r6;
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x131u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00359d7c; }
    r0 = sp;
    r0 = __h18_call_002396f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00359d7c; }
    r3 = r9;
    r2 = r8;
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_0035a09c(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00359d74; }
    r0 = 0x130u;
    r1 = 0x70u;
    r0 = _cfg_rd8s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_00359d60; }
L_00359d38:;
    r3 = (r2) + ((r2 << 1u));
    r1 = (r1) + (0x8u);
    r3 = (r4) + ((r3 << 2u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x74u));
    r2 = (r2) + (0x1u);
    r3 = (r3) + (0x3u);
    r3 = (r3) & ~(0x3u);
    r1 = (r1) + (r3);
    if (!Z) { goto L_00359d38; }
L_00359d60:;
    r0 = _cfg_rd32((r4 + 0x134u));
    r2 = (r1) + (0x20u);
    r0 = (r0) + (r2);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x0u;
L_00359d74:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00359d7c:;
    sp = (sp) + (0x1cu);
    r0 = 0xc8810beau;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a01c, 100)
extern "C" u32 __h18_lift_0035a01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a01c");
extern "C" u32 __h18_lift_0035a01c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x100u);
    r4 = 0x0u;
    r0 = _cfg_rd8s((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_0035a058; }
L_0035a03c:;
    r2 = (r1) + ((r1 << 1u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = (r5) + ((r2 << 2u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r2 + 0x74u), r4);
    _cfg_wr32((r2 + 0x70u), r4);
    if (!Z) { goto L_0035a03c; }
L_0035a058:;
    r1 = 0x70u;
    r0 = r5;
    _cfg_wr8((r5 + 0x130u), r4);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x6060u;
    _cfg_wr16(r5, r0);
    _cfg_wr32((r5 + 0x134u), r4);
    _cfg_wr8((r5 + 0x131u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a288, 60)
extern "C" u32 __h18_lift_0035a288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a288");
extern "C" u32 __h18_lift_0035a288(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x20000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x472a50u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035a2bc; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035a2bc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a6f8, 140)
extern "C" u32 __h18_lift_0035a6f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0035a6f8");
extern "C" u32 __h18_lift_0035a6f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    _cfg_wr32(sp + 28u, r11);
    r6 = r0;
    r0 = (sp) + (0x24u);
    r10 = (~(0x0u));
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x0u;
    r7 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r4); }
    r9 = 0x0u;
    if (!Z) { _cfg_wr32(r5, r12); }
    if (Z) { _cfg_wr32(r5, r10); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r11 = _cfg_rd32(r1); }
    r12 = 0xe0e14402u;
    if (!Z) { _cfg_wr32(r2, r11); }
    if (Z) { r0 = r12; }
    if (Z) { _cfg_wr32(r2, r10); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = r12; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8(r3, r9); }
    if (Z) { _cfg_wr32(r2, r10); }
    r2 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8(r8, r9); }
    r2 = (r0) & (0x80000000u); _cfg_logic_f(r2, N, Z);
    if (!N) { goto L_0035a778; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r9); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r4, r9); }
L_0035a778:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a784, 920)
extern "C" u32 __h18_lift_0035a784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a784");
extern "C" u32 __h18_lift_0035a784(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0x24u);
    r6 = r2; _cfg_logic_f(r6, N, Z);
    r9 = r1;
    r5 = r0;
    r1 = (~(0x0u));
    r0 = 0x1u;
    r10 = r3;
    _cfg_wr32((sp + 0x1cu), r1);
    r2 = (sp) + (0x14u);
    r3 = (sp) + (0x18u);
    _cfg_wr8((sp + 0x10u), r0);
    _cfg_wr8((sp + 0x14u), r0);
    if (Z) { r0 = 0x0u; }
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0xcu), r2);
    _cfg_wr32((sp + 0x8u), r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r7 = 0x0u;
    r8 = r7;
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0x1cu);
    r1 = r9;
    r0 = __h18_call_0035a6f8(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    _cfg_wr32((sp + 0x4u), r0);
    if (N) { goto L_0035a840; }
    r1 = _cfg_rd32((sp + 0x18u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035a818; }
    r1 = _cfg_rd8((sp + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035aad4; }
L_0035a818:;
    r1 = _cfg_rd16(r6);
    r2 = (r1) - (0xff00u);
    r2 = _cfg_sub_f(r2, 0xfeu, N, Z, C, V);
    if (!Z) { r2 = (r1) - (0xfe00u); }
    if (!Z) { r2 = _cfg_sub_f(r2, 0xffu, N, Z, C, V); }
    if (!Z) { goto L_0035aad4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r9, r0); }
    _cfg_wr32(r10, r0);
    r0 = 0xd8e14403u;
L_0035a840:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0035a848:;
    r2 = _cfg_rd32((sp + 0x1cu));
    r4 = r0;
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035a870; }
    r2 = _cfg_rd8((sp + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a870; }
L_0035a864:;
    r0 = 0xd9014401u;
    _cfg_wr32((sp + 0x4u), r0);
    goto L_0035aaf8;
L_0035a870:;
    r2 = _cfg_rd32((sp + 0x48u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a900; }
    r1 = (r1) - (r7);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035a8f8; }
    r1 = _cfg_rd8((sp + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0035a8f8; }
L_0035a898:;
    /* nop/hint */
    r0 = __h18_call_0035a63c(r0, r1, r2, r3);
    r11 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0035a900; }
    r3 = _cfg_rd8s((sp + 0x10u));
    r2 = _cfg_rd32((sp + 0x48u));
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0035a664(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x1cu));
    r1 = (r1) - (r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0035a8dc; }
    r1 = _cfg_rd8((sp + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035a864; }
L_0035a8dc:;
    r1 = _cfg_rd8((sp + 0x10u));
    r8 = (r8) + (r0);
    r6 = (r6) + ((r11 << 1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r7 = (r7) + (r11);
    if (!Z) { r5 = (r5) + (r0); }
    goto L_0035aad4;
L_0035a8f8:;
    r1 = _cfg_rd16((r6 + 0x2u));
    goto L_0035a898;
L_0035a900:;
    (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V);
    if (C) { goto L_0035a924; }
    r0 = _cfg_rd8((sp + 0x10u));
    r8 = (r8) + (0x1u);
    r6 = (r6) + (0x2u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = (r7) + (0x1u);
    if (!Z) { _cfg_wr8(r5, r4); r5 = (r5 + 0x1u); }
    goto L_0035aad4;
L_0035a924:;
    (void)_cfg_sub_f(r4, 0x800u, N, Z, C, V);
    if (C) { goto L_0035a93c; }
    r0 = 0x2u;
    lr = 0x1u;
    _cfg_wr32(sp, r0);
    goto L_0035a95c;
L_0035a93c:;
    r0 = (r4) & (0xf800u);
    (void)_cfg_sub_f(r0, 0xd800u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x2u; }
    lr = r0;
    if (!Z) { r0 = 0x3u; }
    if (Z) { r0 = 0x4u; }
    _cfg_wr32(sp, r0);
L_0035a95c:;
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = (r0) - (r7);
    (void)_cfg_sub_f(r1, lr, N, Z, C, V);
    if (N == V) { goto L_0035a978; }
    r0 = _cfg_rd8((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035aaf8; }
L_0035a978:;
    r0 = _cfg_rd8((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035aac4; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = _cfg_rd32(sp);
    r0 = (r0) - (r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035a864; }
    (void)_cfg_sub_f(lr, 0x1u, N, Z, C, V);
    if (Z) { r12 = _cfg_rd16(r6); }
    if (Z) { goto L_0035a9b0; }
    (void)_cfg_sub_f(lr, 0x2u, N, Z, C, V);
    if (!Z) { r12 = 0x0u; }
    if (Z) { goto L_0035a9f0; }
L_0035a9b0:;
    r0 = _cfg_rd32(sp);
    r4 = r5;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8(r5, r12); }
    if (Z) { goto L_0035aabc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0035aa14; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0xe0u; }
    if (Z) { r1 = (r1) + ((r12 >> 12u)); }
    if (Z) { goto L_0035aa24; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0xf0u; }
    if (Z) { r1 = (r1) + ((r12 >> 18u)); }
    if (Z) { goto L_0035aa24; }
    goto L_0035aabc;
L_0035a9f0:;
    r0 = _cfg_rd16(r6);
    r1 = _cfg_rd16((r6 + 0x2u));
    r0 = (r0 << 10u);
    r1 = (r1) & ~(0xf000u);
    r0 = (r0) + (0xfd000000u);
    r1 = (r1) & ~(0xc10u);
    r0 = (r0) - (0x5f0000u);
    r12 = (r1) + (r0);
    goto L_0035a9b0;
L_0035aa14:;
    r1 = 0xc0u;
    r1 = (r1) + ((r12 >> 6u));
    _cfg_wr8(r4, r1);
    goto L_0035aa28;
L_0035aa24:;
    _cfg_wr8(r4, r1);
L_0035aa28:;
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0035aabc; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r2 = 0x1u;
    if (!Z) { goto L_0035aa64; }
    r2 = (r1) - (0x1u);
    r4 = (r5) + (0x1u);
    r3 = (r2) + ((r2 << 1u));
    r2 = 0x2u;
    r3 = (r3 << 1u);
    r3 = (((r3) & 0xFFu) >= 32u ? 0u : ((r12) >> ((r3) & 31u)));
    r3 = (r3) & (0x3fu);
    r3 = (r3) + (0x80u);
    _cfg_wr8((r5 + 0x1u), r3);
L_0035aa64:;
    r1 = _cfg_asr32(r1, 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0035aabc; }
L_0035aa6c:;
    r3 = (r0) - (r2);
    r3 = (r3) - (0x1u);
    r2 = (r2) + (0x1u);
    r3 = (r3) + ((r3 << 1u));
    r11 = (r0) - (r2);
    r3 = (r3 << 1u);
    r11 = (r11) - (0x1u);
    r3 = (((r3) & 0xFFu) >= 32u ? 0u : ((r12) >> ((r3) & 31u)));
    r11 = (r11) + ((r11 << 1u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r11 = (r11 << 1u);
    r3 = (r3) & (0x3fu);
    r11 = (((r11) & 0xFFu) >= 32u ? 0u : ((r12) >> ((r11) & 31u)));
    r3 = (r3) + (0x80u);
    r11 = (r11) & (0x3fu);
    r11 = (r11) + (0x80u);
    _cfg_wr8((r4 + 0x1u), r3);
    r2 = (r2) + (0x1u);
    _cfg_wr8((r4 + 0x2u), r11);
    r4 = (r4 + 0x2u);
    if (!Z) { goto L_0035aa6c; }
L_0035aabc:;
    r0 = _cfg_rd32(sp);
    r5 = (r5) + (r0);
L_0035aac4:;
    r0 = _cfg_rd32(sp);
    r6 = (r6) + ((lr << 1u));
    r7 = (r7) + (lr);
    r8 = (r8) + (r0);
L_0035aad4:;
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035aaf8; }
    r1 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035a848; }
    r2 = _cfg_rd8((sp + 0x14u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a848; }
L_0035aaf8:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r10, r7); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r9, r8); }
    r0 = _cfg_rd32((sp + 0x4u));
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ab1c, 804)
extern "C" u32 __h18_lift_0035ab1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ab1c");
extern "C" u32 __h18_lift_0035ab1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x3cu);
    r4 = r2; _cfg_logic_f(r4, N, Z);
    r6 = r0;
    r1 = 0x1u;
    r0 = (~(0x0u));
    r9 = r3;
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    r2 = (sp) + (0x20u);
    r3 = (sp) + (0x24u);
    _cfg_wr8((sp + 0x1cu), r1);
    _cfg_wr8((sp + 0x20u), r1);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_wr32((sp + 0xcu), r2);
    _cfg_wr32((sp + 0x8u), r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    r1 = _cfg_rd32((sp + 0x40u));
    r8 = r7;
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r3 = (sp) + (0x1cu);
    r2 = (sp) + (0x18u);
    r0 = __h18_call_0035a6f8(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r5 = r0;
    if (N) { goto L_0035ae2c; }
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { goto L_0035abac; }
    r0 = _cfg_rd8((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035adf0; }
L_0035abac:;
    r1 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r1, 0xefu, N, Z, C, V);
    if (!Z) { goto L_0035adf0; }
    r1 = _cfg_rd8((r4 + 0x1u));
    r0 = (r4) + (0x1u);
    (void)_cfg_sub_f(r1, 0xbbu, N, Z, C, V);
    if (!Z) { goto L_0035adfc; }
    { u32 _a = (r0 + 0x1u); u32 _wb = (r0 + 0x1u); r1 = _cfg_rd8(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0xbfu, N, Z, C, V);
    if (Z) { r7 = 0x3u; }
    if (Z) { r4 = (r0) + (0x1u); }
    if (!Z) { goto L_0035adfc; }
    goto L_0035adf0;
L_0035abe0:;
    r0 = _cfg_rd8(r4);
    r2 = _cfg_rd32((sp + 0x18u));
    r10 = r0;
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035ac08; }
    r2 = _cfg_rd8((sp + 0x1cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ac08; }
L_0035ac00:;
    r5 = 0xd9014401u;
    goto L_0035ae14;
L_0035ac08:;
    r2 = _cfg_rd32((sp + 0x70u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ac98; }
    r1 = (r1) - (r7);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035ac90; }
    r1 = _cfg_rd8((sp + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0035ac90; }
L_0035ac30:;
    /* nop/hint */
    r0 = __h18_call_0035a63c(r0, r1, r2, r3);
    r11 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0035ac98; }
    r3 = _cfg_rd8s((sp + 0x1cu));
    r2 = _cfg_rd32((sp + 0x70u));
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_0035a664(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x18u));
    r1 = (r1) - (r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0035ac74; }
    r1 = _cfg_rd8((sp + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035ac00; }
L_0035ac74:;
    r1 = _cfg_rd8((sp + 0x1cu));
    r8 = (r8) + (r0);
    r4 = (r4) + (r11);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r7 = (r7) + (r11);
    if (!Z) { r6 = (r6) + ((r0 << 1u)); }
    goto L_0035adf0;
L_0035ac90:;
    r1 = _cfg_rd8((r4 + 0x1u));
    goto L_0035ac30;
L_0035ac98:;
    (void)_cfg_sub_f(r10, 0x80u, N, Z, C, V);
    if (C) { goto L_0035acbc; }
    r0 = _cfg_rd8((sp + 0x1cu));
    r8 = (r8) + (0x1u);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = (r7) + (0x1u);
    if (!Z) { _cfg_wr16(r6, r10); r6 = (r6 + 0x2u); }
    goto L_0035adf0;
L_0035acbc:;
    r12 = 0xd8e14403u;
    r0 = (r10) & (0xe0u);
    (void)_cfg_sub_f(r0, 0xc0u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_0035acf8; }
    r0 = (r10) & (0xf0u);
    (void)_cfg_sub_f(r0, 0xe0u, N, Z, C, V);
    if (Z) { r1 = 0x3u; }
    if (Z) { goto L_0035acf8; }
    r0 = (r10) & (0xf8u);
    (void)_cfg_sub_f(r0, 0xf0u, N, Z, C, V);
    if (Z) { r1 = 0x4u; }
    if (Z) { r2 = 0x2u; }
    if (Z) { goto L_0035acfc; }
    goto L_0035ad1c;
L_0035acf8:;
    r2 = 0x1u;
L_0035acfc:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = (r0) - (r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0035ad24; }
    r0 = _cfg_rd8((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ad24; }
    goto L_0035ae14;
L_0035ad1c:;
    r5 = r12;
    goto L_0035ae14;
L_0035ad24:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r4); }
    if (Z) { goto L_0035ad90; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r4); }
    if (Z) { r0 = (r0) & (0x1fu); }
    if (Z) { goto L_0035ad60; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r4); }
    if (Z) { r0 = (r0) & (0xfu); }
    if (Z) { goto L_0035ad60; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r4); }
    if (Z) { r0 = (r0) & (0x7u); }
    if (!Z) { goto L_0035ad1c; }
L_0035ad60:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = 0x1u;
    if (Z || (N != V)) { goto L_0035ad90; }
L_0035ad6c:;
    r10 = _cfg_rd8((r4 + r3));
    r11 = (r10) & (0xc0u);
    (void)_cfg_sub_f(r11, 0x80u, N, Z, C, V);
    if (!Z) { goto L_0035ad1c; }
    r10 = (r10) & (0x3fu);
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    r0 = (r10) + ((r0 << 6u));
    if (N != V) { goto L_0035ad6c; }
L_0035ad90:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ad1c; }
    r3 = _cfg_rd8((sp + 0x1cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ade4; }
    r3 = _cfg_rd32((sp + 0x18u));
    r3 = (r3) - (r8);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035ac00; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr16(r6, r0); }
    if (Z) { goto L_0035ade0; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0035ade0; }
    r3 = 0xd7c0u;
    r12 = (r0) & ~(0xfc00u);
    r3 = (r3) + ((r0 >> 10u));
    r0 = (r12) + (0xdc00u);
    _cfg_wr16(r6, r3);
    _cfg_wr16((r6 + 0x2u), r0);
L_0035ade0:;
    r6 = (r6) + ((r2 << 1u));
L_0035ade4:;
    r8 = (r8) + (r2);
    r4 = (r4) + (r1);
    r7 = (r7) + (r1);
L_0035adf0:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ae14; }
L_0035adfc:;
    r1 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035abe0; }
    r0 = _cfg_rd8((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035abe0; }
L_0035ae14:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r9, r7); }
    r0 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = r5;
L_0035ae2c:;
    sp = (sp) + (0x4cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035afc8, 56)
extern "C" u32 __h18_lift_0035afc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035afc8");
extern "C" u32 __h18_lift_0035afc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x70040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x472ad8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b000, 68)
extern "C" u32 __h18_lift_0035b000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b000");
extern "C" u32 __h18_lift_0035b000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r1 = 0x10042u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x472ad8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b044, 64)
extern "C" u32 __h18_lift_0035b044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b044");
extern "C" u32 __h18_lift_0035b044(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x20002u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x472ad8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035f404, 80)
extern "C" u32 func_0035f404(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420bf4u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x14u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x18u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x19u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x1au)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x24u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x28u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x2cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x30u)) = static_cast<u8>(0x1u);
    return a0;
}

// DECOMP_FUNC(0x0035fb6c, 140)
extern "C" u32 __h18_lift_0035fb6c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0035fb6c");
extern "C" u32 __h18_lift_0035fb6c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = (sp) + (0x18u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r6 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_get_tls();
    r8 = 0x120106u;
    _cfg_wr32((r4 + 0x80u), r8);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r12);
    }
    r7 = 0xc00u;
    r1 = (r7) | ((r1 << 14u));
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = 0x400u;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = (r1) | ((r3 << 20u));
    lr = (r4) + (0x1cu);
    r0 = (r0) | (0x2u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0xcu;
    lr = (r4) + (0x24u);
    r0 = (r0) | ((r12 << 4u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = 0x4719e8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035fbec; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035fbec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035fbf8, 68)
extern "C" u32 __h18_lift_0035fbf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035fbf8");
extern "C" u32 __h18_lift_0035fbf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x180000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x4719e8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035fc34; }
    r1 = (r4) + (0x8u);
    r2 = 0x40u;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035fc34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035fc3c, 336)
extern "C" u32 __h18_lift_0035fc3c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0035fc3c");
extern "C" u32 __h18_lift_0035fc3c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 56u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, r12);
    _cfg_wr32(sp + 52u, lr);
    r4 = (sp) + (0x38u);
    { u32 _b = r4;
    r11 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((sp + 0x6cu));
    r1 = _cfg_rd32((sp + 0x7cu));
    r5 = _cfg_rd32((sp + 0x4cu));
    r6 = _cfg_rd32((sp + 0x54u));
    r7 = _cfg_rd32((sp + 0x5cu));
    r8 = _cfg_rd32((sp + 0x64u));
    lr = _cfg_rd32((sp + 0x44u));
    r4 = _cfg_get_tls();
    r2 = 0x140312u;
    r10 = 0x0u;
    r9 = 0xcu;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    r2 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x4u), r2);
    r2 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = (r9) | ((r0 << 4u));
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = (r4) + (0x18u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r2 = (r4) + (0x10u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r12);
    _cfg_wr32(_b + 4u, lr);
    }
    r2 = _cfg_rd32((sp + 0x74u));
    _cfg_wr32((r4 + 0x2cu), r2);
    r2 = (r3 << 6u);
    r3 = 0x400u;
    r2 = (r3) | ((r2 << 14u));
    r2 = (r2) | (0x2u);
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r4 + 0x34u), r2);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = 0x800u;
    r1 = (r9) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x38u), r2);
    r2 = (r10) | ((r12 << 20u));
    r10 = (r4) + (0x3cu);
    r2 = (r2) | (0x2u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = (r3) | ((r6 << 17u));
    r2 = (r2) | (0x2u);
    _cfg_wr32((r4 + 0x44u), r2);
    r2 = _cfg_rd32((sp + 0x50u));
    r12 = (lr) + ((lr << 2u));
    r10 = (r4) + (0x6cu);
    _cfg_wr32((r4 + 0x48u), r2);
    r3 = _cfg_rd32((sp + 0x40u));
    r2 = 0xau;
    r12 = (r2) | ((r12 << 10u));
    _cfg_wr32((r4 + 0x50u), r3);
    _cfg_wr32((r4 + 0x4cu), r12);
    r12 = (r5) + ((r5 << 2u));
    r3 = _cfg_rd32((sp + 0x48u));
    r12 = (r2) | ((r12 << 10u));
    _cfg_wr32((r4 + 0x54u), r12);
    _cfg_wr32((r4 + 0x58u), r3);
    r3 = _cfg_rd32((sp + 0x58u));
    r12 = (r7) + ((r7 << 1u));
    r12 = (r2) | ((r12 << 10u));
    _cfg_wr32((r4 + 0x60u), r3);
    _cfg_wr32((r4 + 0x5cu), r12);
    r3 = _cfg_rd32((sp + 0x60u));
    r2 = (r2) | ((r8 << 10u));
    { u32 _a = (r4 + 0x64u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd32((sp + 0x68u));
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((sp + 0x78u));
    _cfg_wr32((r4 + 0x78u), r0);
    r0 = 0x4719e8u;
    _cfg_wr32((r4 + 0x74u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035fd7c; }
    r0 = _cfg_rd32((sp + 0x70u));
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035fd7c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035fd8c, 112)
extern "C" u32 __h18_lift_0035fd8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035fd8c");
extern "C" u32 __h18_lift_0035fd8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0035fda4; }
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
L_0035fda4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r3 = 0x30042u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0x4719e8u;
    r1 = (r2) | ((r1 << 14u));
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035fdfc, 308)
extern "C" u32 __h18_lift_0035fdfc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0035fdfc");
extern "C" u32 __h18_lift_0035fdfc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 56u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, r12);
    _cfg_wr32(sp + 52u, lr);
    r4 = (sp) + (0x3cu);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x44u);
    r0 = _cfg_rd32((sp + 0x64u));
    { u32 _b = r4;
    r6 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((sp + 0x74u));
    r7 = _cfg_rd32((sp + 0x4cu));
    r8 = _cfg_rd32((sp + 0x54u));
    r9 = _cfg_rd32((sp + 0x5cu));
    r12 = _cfg_rd32((sp + 0x38u));
    r4 = _cfg_get_tls();
    r2 = 0x902d0u;
    r10 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    r2 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x4u), r2);
    r2 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x24u), r0);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = (r4) + (0x10u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    _cfg_wr32(_b + 16u, r9);
    }
    r2 = _cfg_rd32((sp + 0x6cu));
    _cfg_wr32((r4 + 0x28u), r2);
    r2 = (r3 << 6u);
    r3 = 0x400u;
    r2 = (r3) | ((r2 << 14u));
    r2 = (r2) | (0x2u);
    _cfg_wr32((r4 + 0x2cu), r1);
    _cfg_wr32((r4 + 0x30u), r2);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = 0x800u;
    _cfg_wr32((r4 + 0x34u), r2);
    r2 = (r10) | ((r5 << 20u));
    r10 = (r4) + (0x38u);
    r2 = (r2) | (0x2u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (r3) | ((r8 << 17u));
    r2 = (r2) | (0x2u);
    _cfg_wr32((r4 + 0x40u), r2);
    r2 = _cfg_rd32((sp + 0x50u));
    r3 = (r6) + ((r6 << 2u));
    r10 = (r4) + (0x48u);
    _cfg_wr32((r4 + 0x44u), r2);
    r2 = 0xau;
    r3 = (r2) | ((r3 << 10u));
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, lr);
    }
    r3 = (r7) + ((r7 << 2u));
    r10 = (r4) + (0x50u);
    r3 = (r2) | ((r3 << 10u));
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r11);
    }
    r12 = (r9) + ((r9 << 1u));
    r3 = _cfg_rd32((sp + 0x58u));
    r2 = (r2) | ((r12 << 10u));
    r10 = (r4) + (0x60u);
    { u32 _a = (r4 + 0x58u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd32((sp + 0x60u));
    r3 = 0xcu;
    r0 = (r3) | ((r0 << 4u));
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r3) | ((r1 << 4u));
    r0 = _cfg_rd32((sp + 0x70u));
    _cfg_wr32((r4 + 0x6cu), r0);
    r0 = 0x4719e8u;
    _cfg_wr32((r4 + 0x68u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035ff20; }
    r0 = _cfg_rd32((sp + 0x68u));
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035ff20:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ff30, 60)
extern "C" u32 __h18_lift_0035ff30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ff30");
extern "C" u32 __h18_lift_0035ff30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x250000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x4719e8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035ff64; }
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035ff64:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ff6c, 108)
extern "C" u32 __h18_lift_0035ff6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ff6c");
extern "C" u32 __h18_lift_0035ff6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r4 = _cfg_get_tls();
    r0 = 0x240282u;
    r12 = 0xau;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    r9 = _cfg_rd32(_b + 16u);
    }
    r10 = (r4) + (0x4u);
    r1 = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x28u), r3);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    _cfg_wr32(_b + 16u, r9);
    }
    r6 = (r4) + (0x2cu);
    r0 = (r12) | ((r3 << 5u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x4719e8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035ffcc; }
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035ffcc:;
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

// DECOMP_FUNC(0x0035ffd8, 112)
extern "C" u32 __h18_lift_0035ffd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035ffd8");
extern "C" u32 __h18_lift_0035ffd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0035fff0; }
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
L_0035fff0:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r3 = 0x40042u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0x4719e8u;
    r1 = (r2) | ((r1 << 14u));
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360304, 16)
extern "C" u32 func_00360304(u32 a0, u32 a1, u32 a2, u32 a3) {
    f32 f0 = *reinterpret_cast<const f32*>((0x4e6f14u + 0x8u));
    return 0x4e6f14u;
}

// DECOMP_FUNC(0x003607f8, 60)
extern "C" u32 __h18_lift_003607f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003607f8");
extern "C" u32 __h18_lift_003607f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x50040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360834, 92)
extern "C" u32 __h18_lift_00360834(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00360834");
extern "C" u32 __h18_lift_00360834(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_get_tls();
    r12 = 0x110102u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0xcu), r1);
    r1 = _cfg_rd16((sp + 0x18u));
    _cfg_wr16((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x471bacu;
    _cfg_wr32((r4 + 0x14u), r3);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360890, 92)
extern "C" u32 __h18_lift_00360890(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00360890");
extern "C" u32 __h18_lift_00360890(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_get_tls();
    r12 = 0x120102u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0xcu), r1);
    r1 = _cfg_rd16((sp + 0x18u));
    _cfg_wr16((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x471bacu;
    _cfg_wr32((r4 + 0x14u), r3);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003608ec, 92)
extern "C" u32 __h18_lift_003608ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003608ec");
extern "C" u32 __h18_lift_003608ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_get_tls();
    r12 = 0x100102u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0xcu), r1);
    r1 = _cfg_rd16((sp + 0x18u));
    _cfg_wr16((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x471bacu;
    _cfg_wr32((r4 + 0x14u), r3);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360948, 92)
extern "C" u32 __h18_lift_00360948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00360948");
extern "C" u32 __h18_lift_00360948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_get_tls();
    r12 = 0x180102u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0xcu), r1);
    r1 = _cfg_rd16((sp + 0x18u));
    _cfg_wr16((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x471bacu;
    _cfg_wr32((r4 + 0x14u), r3);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003609a4, 60)
extern "C" u32 __h18_lift_003609a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003609a4");
extern "C" u32 __h18_lift_003609a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x1c0040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd16(sp);
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003609e0, 48)
extern "C" u32 __h18_lift_003609e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003609e0");
extern "C" u32 __h18_lift_003609e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x2c0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360a10, 60)
extern "C" u32 __h18_lift_00360a10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360a10");
extern "C" u32 __h18_lift_00360a10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x10040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360a4c, 48)
extern "C" u32 __h18_lift_00360a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360a4c");
extern "C" u32 __h18_lift_00360a4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x270000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360a7c, 60)
extern "C" u32 __h18_lift_00360a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360a7c");
extern "C" u32 __h18_lift_00360a7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x30040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360ab8, 48)
extern "C" u32 __h18_lift_00360ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360ab8");
extern "C" u32 __h18_lift_00360ab8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x260000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360ae8, 48)
extern "C" u32 __h18_lift_00360ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360ae8");
extern "C" u32 __h18_lift_00360ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x2b0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360b18, 60)
extern "C" u32 __h18_lift_00360b18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360b18");
extern "C" u32 __h18_lift_00360b18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x280000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00360b4c; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00360b4c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360b54, 60)
extern "C" u32 __h18_lift_00360b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360b54");
extern "C" u32 __h18_lift_00360b54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x70040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360b90, 60)
extern "C" u32 __h18_lift_00360b90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360b90");
extern "C" u32 __h18_lift_00360b90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x1a0040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd16(sp);
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360bcc, 60)
extern "C" u32 __h18_lift_00360bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360bcc");
extern "C" u32 __h18_lift_00360bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0xf0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00360c00; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00360c00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360c08, 60)
extern "C" u32 __h18_lift_00360c08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360c08");
extern "C" u32 __h18_lift_00360c08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x200040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360c44, 60)
extern "C" u32 __h18_lift_00360c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360c44");
extern "C" u32 __h18_lift_00360c44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0xd0040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360c80, 60)
extern "C" u32 __h18_lift_00360c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360c80");
extern "C" u32 __h18_lift_00360c80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x220040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd16(sp);
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = 0x471bacu;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036154c, 452)
extern "C" u32 __h18_lift_0036154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036154c");
extern "C" u32 __h18_lift_0036154c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r5 = r0;
    r6 = r1; _cfg_logic_f(r6, N, Z);
    r10 = (r0) + (0x100u);
    r8 = r2;
    r9 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x10u));
    if (!Z) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    r1 = r3;
    r7 = (~(0x0u));
    r4 = 0x0u;
    if (Z) { goto L_00361588; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003615b4; }
    goto L_00361590;
L_00361588:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003616a4; }
L_00361590:;
    _cfg_wr32((r5 + 0x120u), r7);
    _cfg_wr32((r5 + 0x124u), r7);
    _cfg_wr32((r5 + 0x128u), r7);
    _cfg_wr32((r5 + 0x12cu), r7);
    r5 = (r5 + 0x12cu);
    r0 = 0x0u;
    r1 = 0x5u;
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr16((r10 + 0x34u), r1);
    goto L_00361704;
L_003615b4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x120u), r7); }
    if (Z) { goto L_003615fc; }
    r0 = _cfg_rd16((r5 + 0x20u));
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    r2 = (r0) + (0x2u);
    r0 = (r0) + (0x5u);
    r11 = (r0) & ~(0x3u);
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (C && !Z) { goto L_003616a0; }
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (!C) { r0 = (r1) + (r2); }
    if (!C) { (void)_cfg_sub_f(r6, r0, N, Z, C, V); }
    if (!C) { r2 = (r6) - (r1); }
    r0 = r6;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x120u), r4);
    r4 = r11;
L_003615fc:;
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x124u), r7); }
    if (Z) { goto L_00361640; }
    r0 = _cfg_rd16((r5 + 0x22u));
    r1 = 0xa6u;
    r2 = (r0) * (r1);
    r0 = (r2) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r11 = (r4) + (r0);
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (C && !Z) { goto L_003616a0; }
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (r6) + (r4);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x124u), r4);
    r4 = r11;
L_00361640:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x128u), r7); }
    if (Z) { goto L_00361680; }
    r0 = (r4) + (0x44u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    r2 = 0x44u;
    if (C && !Z) { goto L_003616a0; }
    r0 = (r6) + (r4);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (!C) { r1 = (r9) + (0x44u); }
    if (!C) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!C) { r2 = (r0) - (r9); }
    r1 = r9;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x128u), r4);
    r4 = (r4) + (0x44u);
L_00361680:;
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x12cu), r7); }
    if (Z) { goto L_003616d0; }
    r2 = 0xa46cu;
    r1 = (r4) + (r2);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (!C || Z) { goto L_003616a8; }
L_003616a0:;
    r0 = 0x0u;
L_003616a4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_003616a8:;
    r3 = (r6) + (r4);
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (!C) { r1 = (r0) + (0xa400u); }
    if (!C) { r1 = (r1) + (0x6cu); }
    if (!C) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (!C) { r2 = (r3) - (r0); }
    r1 = r0;
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x12cu), r4);
L_003616d0:;
    r0 = 0x0u;
    _cfg_wr16((r10 + 0x1eu), r0);
    r1 = (r5) + (0x300u);
    _cfg_wr16((r10 + 0x36u), r0);
    _cfg_wr16((r10 + 0x4au), r0);
    _cfg_wr16((r1 + 0x52u), r0);
    r0 = (r5) + (0x300u);
    r1 = 0xabu;
    r0 = (r0) + (0x55u);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = 0x5u;
    _cfg_wr32((r5 + 0x130u), r8);
    _cfg_wr16((r10 + 0x34u), r0);
L_00361704:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00361ac8, 20)
extern "C" u32 __h18_lift_00361ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361ac8");
extern "C" u32 __h18_lift_00361ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e3b0u;
    _cfg_wr32((r2 + 0x14u), r0);
    r2 = (r2 + 0x14u);
    _cfg_wr32((r2 + 0x40u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00366804, 52)
extern "C" u32 __h18_lift_00366804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366804");
extern "C" u32 __h18_lift_00366804(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r3 = 0x4e9dc8u;
    r1 = 0x0u;
L_00366810:;
    r2 = _cfg_rd32((r3 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_00366824; }
    r2 = 0x0u;
    _cfg_wr32((r3 + (r1 << 2u)), r2);
L_00366824:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00366810; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036acc0, 16)
extern "C" u32 func_0036acc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421170u);
    return a0;
}

// DECOMP_FUNC(0x0036b058, 536)
extern "C" u32 __h18_lift_0036b058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036b058");
extern "C" u32 __h18_lift_0036b058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = 0x0u;
    r7 = r0;
    r8 = r1;
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r2); }
    if (Z || (N != V)) { goto L_0036b268; }
L_0036b07c:;
    r0 = 0x4091f4u;
    r1 = _cfg_rd32((r7 + 0x14u));
    r0 = _cfg_rd32(r0);
    r5 = _cfg_rd32((r1 + (r4 << 2u)));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_0036b254; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036b0c4; }
    r0 = (r0) + ((r5 << 4u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
L_0036b0c4:;
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0036b254; }
    r2 = _cfg_rd32((r8 + 0x54u));
    r3 = _cfg_rd32((r8 + 0x44u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    r6 = _cfg_rd32(r0);
    r10 = _cfg_rd32((r2 + (r4 << 2u)));
    r9 = _cfg_rd32((r3 + (r4 << 2u)));
    if (Z) { r1 = 0x3b80000u; }
    if (Z) { r11 = 0x70000u; }
    if (!Z) { r1 = 0x18u; }
    if (!Z) { r11 = 0x20u; }
    _cfg_logic_f((r1) & (r6), N, Z);
    r0 = 0x0u;
    if (Z) { goto L_0036b11c; }
    r2 = (r10) + (0x18u);
    r1 = (r10) + (0xcu);
    r0 = r9;
    r0 = __h18_call_002364e8(r0, r1, r2, r3);
    r0 = 0x1u;
L_0036b11c:;
    _cfg_logic_f((r6) & (r11), N, Z);
    if (Z) { goto L_0036b140; }
    { u32 _b = r10;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r9) + (0x30u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r9 + 0x3cu));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r9 + 0x3cu), r0);
    goto L_0036b148;
L_0036b140:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036b254; }
L_0036b148:;
    r0 = _cfg_rd32((r9 + 0x3cu));
    r6 = r9;
    r0 = (r0) & ~(0x40000000u);
    _cfg_wr32((r9 + 0x3cu), r0);
    r1 = _cfg_rd8((r7 + 0x5bu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) | (0x8u); }
    if (Z) { r0 = (r0) & ~(0x8u); }
    _cfg_wr32((r6 + 0x3cu), r0);
    r0 = _cfg_rd8((r7 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x3cu));
    if (!Z) { r0 = (r0) | (0x10u); }
    if (Z) { r0 = (r0) & ~(0x10u); }
    _cfg_wr32((r6 + 0x3cu), r0);
    r0 = _cfg_rd8((r7 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x3cu));
    if (!Z) { r0 = (r0) | (0x4u); }
    if (Z) { r0 = (r0) & ~(0x4u); }
    _cfg_wr32((r6 + 0x3cu), r0);
    r1 = _cfg_rd32((r6 + 0x3cu));
    r0 = 0x8u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0036b1f4; }
    r1 = (r1) & ~(0x600u);
    r0 = (r6) + (0x30u);
    _cfg_wr32((r9 + 0x3cu), r1);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0036b1f4; }
    s[1] = _cfg_rd32((r0 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0036b1f4; }
    r1 = (r1) | (0x400u);
    _cfg_wr32((r6 + 0x3cu), r1);
    r0 = _cfg_rd32(r0);
    r2 = r6;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = (r1) | (0x200u); }
    if (Z) { _cfg_wr32((r2 + 0x3cu), r0); }
L_0036b1f4:;
    r0 = r6;
    r0 = __h18_call_002364b0(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_00236454(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_00236420(r0, r1, r2, r3);
    { u32 _a = (r7 + 0x64u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0036b254; }
    r0 = (r0) + ((r5 << 6u));
    { u32 _b = r9;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r10 = _cfg_rd32(_b + 20u);
    r11 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r10);
    _cfg_wr32(_b + 24u, r11);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r9) + (0x20u);
    r6 = (r9) + (0x30u);
    r11 = (r0) + (0x20u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r9 = _cfg_rd32((r9 + 0x3cu));
    { u32 _b = r6;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r0 + 0x3cu), r9);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (r0) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r10);
    }
L_0036b254:;
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036b07c; }
L_0036b268:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036e0a0, 36)
extern "C" u32 __h18_lift_0036e0a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e0a0");
extern "C" u32 __h18_lift_0036e0a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4212e8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x18u);
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r0 = (r0) - (0x10u);
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r0 = (r0) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00373f78, 200)
extern "C" u32 __h18_lift_00373f78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00373f78");
extern "C" u32 __h18_lift_00373f78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r2;
    r0 = 0x4214b0u;
    s[0] = _cfg_rd32((sp + 0x18u));
    r6 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r5);
    }
    r0 = (r5) + (0x284u);
    _cfg_wr32((r4 + 0xcu), r6);
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0x14u), r6);
    r1 = _cfg_rd32((r4 + 0x18u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x24u), r3);
    _cfg_wr32((r4 + 0x20u), r6);
    _cfg_wr32((r4 + 0x28u), r6);
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x30u), r6);
    _cfg_wr32((r4 + 0x34u), r6);
    _cfg_wr32((r4 + 0x38u), r6);
    _cfg_wr32((r4 + 0x3cu), r6);
    _cfg_wr32((r4 + 0x40u), r6);
    _cfg_wr32((r4 + 0x44u), r6);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r6);
    _cfg_wr32((r4 + 0x50u), r1);
    _cfg_wr32((r4 + 0x4cu), r6);
    _cfg_wr32((r4 + 0x54u), r1);
    r1 = _cfg_rd32((r5 + 0x284u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_002acc58(r0, r1, r2, r3);
    { u32 _a = (r0 + 0x2cu); u32 _wb = (r0 + 0x2cu); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r5 + 0x28cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    r0 = r4;
    _cfg_wr32((r4 + 0x20u), r6);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x00376fe0, 36)
extern "C" void func_00376fe0(u32 base) {
    *reinterpret_cast<u32*>(base + 0x4u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0x421598u);
    *reinterpret_cast<u8*>(base + 0x8u) = static_cast<u8>(0x2fu);
    *reinterpret_cast<u8*>(base + 0x9u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x003773f0, 28)
extern "C" u32 ui_func_003773f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0037b6c0(a0, 0x0u, a2, a3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x42160cu);
    return t0;
}

// DECOMP_FUNC(0x003775e4, 64)
extern "C" u32 __h18_lift_003775e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003775e4");
extern "C" u32 __h18_lift_003775e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4219b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r0 + 0x8u), r4);
    r0 = (r0 + 0x8u);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00150db8(r0, r1, r2, r3);
    r1 = 0x42162cu;
    _cfg_wr32((r0 + 0x20cu), r4);
    r2 = (r1) + (0x20u);
    _cfg_wr32(r0, r2);
    r0 = (r0 - 0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x21cu), r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00378c64, 236)
extern "C" u32 __h18_lift_00378c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00378c64");
extern "C" u32 __h18_lift_00378c64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x421690u;
    r3 = 0x42167cu;
    r12 = (r0) + (0x4u);
    _cfg_wr32(r0, r2);
    r1 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = (r0) + (0x30u);
    r3 = 0x421668u;
    _cfg_wr32((r0 + 0xcu), r0);
    r12 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r0);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x3cu);
    _cfg_wr32((r0 + 0x38u), r12);
    r2 = (r0) + (0x40u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (r0) + (0x54u);
    _cfg_wr32((r0 + 0x48u), r1);
    _cfg_wr32((r0 + 0x44u), r2);
    r2 = (r0) + (0x50u);
    _cfg_wr32((r0 + 0x4cu), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x5cu);
    _cfg_wr32((r0 + 0x58u), r12);
    r2 = (r0) + (0x60u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (r0) + (0x74u);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x64u), r2);
    r2 = (r0) + (0x70u);
    _cfg_wr32((r0 + 0x6cu), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x7cu);
    r2 = (r0) + (0x80u);
    _cfg_wr32((r0 + 0x78u), r12);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r0) + (0xb0u);
    _cfg_wr32((r0 + 0x84u), r2);
    _cfg_wr32((r0 + 0xa8u), r3);
    r3 = 0x421b3cu;
    r12 = 0x421b0cu;
    _cfg_wr32((r0 + 0xacu), r1);
    _cfg_wr32((r0 + 0xb0u), r3);
    _cfg_wr32((r0 + 0xa4u), r12);
    _cfg_wr32((r0 + 0xb4u), r1);
    _cfg_wr32((r0 + 0xb8u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00378d50, 16)
extern "C" u32 func_00378d50(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421690u);
    return a0;
}

// DECOMP_FUNC(0x00379038, 112)
extern "C" u32 __h18_lift_00379038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379038");
extern "C" u32 __h18_lift_00379038(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = _cfg_rd8((r0 + 0x5eu));
    r2 = 0x4216a8u;
    r1 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32(r0, r2);
    if (Z) { goto L_00379090; }
    _cfg_wr8((r0 + 0x5eu), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    r2 = _cfg_rd8((r0 + 0x5du));
    r12 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_00379090; }
L_0037907c:;
    r4 = (r12) + ((r3 << 2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x24u), r1);
    if (!Z) { goto L_0037907c; }
L_00379090:;
    r2 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x1cu), r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003795e8, 120)
extern "C" u32 __h18_lift_003795e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003795e8");
extern "C" u32 __h18_lift_003795e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4216c8u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = 0x0u;
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd8((r0 + 0x10eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379648; }
    _cfg_wr8((r0 + 0x10eu), r2);
    r12 = _cfg_rd8((r0 + 0x10du));
    r1 = r0;
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00379648; }
L_0037961c:;
    r12 = (r1) + ((r3 << 2u));
    r4 = (r1) + ((r3 << 3u));
    _cfg_wr32((r12 + 0x44u), r2);
    _cfg_wr32((r12 + 0x54u), r2);
    _cfg_wr32((r4 + 0x64u), r2);
    _cfg_wr32((r4 + 0x68u), r2);
    _cfg_wr32((r12 + 0x84u), r2);
    r12 = _cfg_rd8((r1 + 0x10du));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037961c; }
L_00379648:;
    r1 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x30u), r2); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00379ea0, 20)
extern "C" u32 func_00379ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x41479cu + (a1 << 0x2u))));
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(t0);
    return a0;
}

// DECOMP_FUNC(0x00379eb4, 32)
extern "C" u32 __h18_lift_00379eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379eb4");
extern "C" u32 __h18_lift_00379eb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x414698u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r3 = r0;
    s[0] = _cfg_rd32(r1);
    r0 = __h18_call_00379da4(r0, r1, r2, r3);
    r0 = r3;
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037a028, 200)
extern "C" u32 __h18_lift_0037a028(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a028");
extern "C" u32 __h18_lift_0037a028(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r7 = r0;
    r0 = __h18_call_00379828(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x2bc8u;
    r4 = 0x0u;
    r9 = 0x2du;
    r10 = 0x1u;
    r5 = _cfg_rd16((r0 + r7));
    r8 = (r7) + (0xf4u);
L_0037a054:;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0037a0d8; }
    r1 = 0x7u;
    r0 = r6;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r2 = (r7) + ((r4 << 4u));
    r3 = ((r4) >= 32u ? 0u : ((r10) << ((r4) & 31u)));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = r0;
    _cfg_wr8((r0 + 0x4u), r9);
    r2 = (r2) + (0x2800u);
    _cfg_wr32((r0 + 0x10u), r8);
    r0 = (r0 + 0x10u);
    r2 = (r2) + (0x184u);
    _cfg_wr32((r0 + 0x4u), r3);
    r0 = _cfg_rd32((r2 + 0xcu));
    r3 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N == V) { s[0] = _cfg_rd32((r2 + 0x4u)); }
    if (N == V) { goto L_0037a0cc; }
    s[1] = r0;
    s[3] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_rd32(r2);
    s[2] = r3;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
L_0037a0cc:;
    r0 = r6;
    _cfg_wr32((r1 + 0x18u), s[0]);
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
L_0037a0d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    r5 = (((r5 >> 1u)) >= 32u ? 0u : ((r5) >> (((r5 >> 1u)) & 31u)));
    if (!C) { goto L_0037a054; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

// DECOMP_FUNC(0x0037a0f0, 184)
extern "C" u32 __h18_lift_0037a0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a0f0");
extern "C" u32 __h18_lift_0037a0f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00379ad0(r0, r1, r2, r3);
    r0 = 0x2bc8u;
    r1 = _cfg_rd16((r0 + r4));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0037a128; }
    r0 = (r4) + (0x2800u);
    r0 = (r0) + (0x184u);
    r2 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) + (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0xcu), r2); }
L_0037a128:;
    r1 = (r1 >> 1u);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0037a150; }
    r0 = (r4) + (0x2800u);
    r0 = (r0) + (0x194u);
    r2 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) + (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0xcu), r2); }
L_0037a150:;
    r1 = (r1 >> 1u);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0037a178; }
    r0 = (r4) + (0x2800u);
    r0 = (r0) + (0x1a4u);
    r2 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) + (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0xcu), r2); }
L_0037a178:;
    r0 = (r1 << 30u);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0037a1a0; }
    r0 = (r4) + (0x2800u);
    r0 = (r0) + (0x1b4u);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r1) + (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0xcu), r1); }
L_0037a1a0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037a3cc, 48)
extern "C" u32 func_0037a3cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421738u);
    u32 t0 = (a0 + 0x1000u);
    u32 t1 = (t0 + 0xd50u);
    u32 t2 = func_0037d814(t1, 0x421738u, a2, a3);
    u32 t3 = (t2 - 0x1c00u);
    u32 t4 = (t3 - 0x5cu);
    u32 t5 = func_0037f398(t4, 0u, 0u, 0u);
    u32 t6 = (t5 - 0xf4u);
    return t6;
}

// DECOMP_FUNC(0x0037b324, 44)
extern "C" u32 __h18_lift_0037b324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b324");
extern "C" u32 __h18_lift_0037b324(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4217e8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x2c4u);
    r0 = __h18_call_0037bc74(r0, r1, r2, r3);
    r0 = (r0) - (0x5cu);
    r0 = __h18_call_00235df8(r0, r1, r2, r3);
    r0 = (r0) - (0x174u);
    r0 = __h18_call_0037fbb8(r0, r1, r2, r3);
    r0 = (r0) - (0xf4u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b384, 124)
extern "C" u32 __h18_lift_0037b384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b384");
extern "C" u32 __h18_lift_0037b384(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    r0 = 0x56415743u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_0037b3f4; }
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (0xfe000000u);
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (C && !Z) { goto L_0037b3f4; }
    r6 = r1;
    r0 = r1;
    r0 = __h18_call_003e87d4(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_003e876c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b3f4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b3f4; }
    r0 = (r0) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r0);
    r1 = (r5) + (0x8u);
    r0 = r4;
    _cfg_wr32(r4, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0037b3f4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b628, 112)
extern "C" u32 __h18_lift_0037b628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b628");
extern "C" u32 __h18_lift_0037b628(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r12 = _cfg_rd8((r0 + 0x180u));
    r4 = r3;
    r3 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b680; }
    (void)_cfg_sub_f(r2, 0x54u, N, Z, C, V);
    if (!C) { goto L_0037b680; }
    r12 = r1; _cfg_logic_f(r12, N, Z);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0037b674; }
    r1 = 0x37b690u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = r4;
    _cfg_wr32(sp, r1);
    r1 = (r0) + (0x10cu);
    r0 = r12;
    r0 = __h18_call_0037a8d8(r0, r1, r2, r3);
L_0037b674:;
    r1 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037b684; }
L_0037b680:;
    r0 = 0x0u;
L_0037b684:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b9d4, 20)
extern "C" u32 __h18_lift_0037b9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b9d4");
extern "C" u32 __h18_lift_0037b9d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4218e0u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bc74, 84)
extern "C" u32 __h18_lift_0037bc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bc74");
extern "C" u32 __h18_lift_0037bc74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x421924u;
    r1 = (r0) + (0x20u);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0xcu), r1);
    r0 = _cfg_rd8((r4 + 0x261u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037bcb4; }
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x260u), r2);
    _cfg_wr8((r4 + 0x261u), r1);
    r1 = r2;
    r0 = (r4) + (0xcu);
    _cfg_wr32((r0 + 0x4u), r1);
L_0037bcb4:;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_0037b9d4(r0, r1, r2, r3);
    r0 = (r0) - (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bec4, 76)
extern "C" u32 func_0037bec4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    if (t0 != 0x4d545343u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x8u)));
    u32 t2 = (t1 + 0xfe000000u);
    if (t2 > 0x10000u) return t2;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(a1);
    u32 t3 = func_003e68fc(a1, a1, 0x4d545343u, a3);
    u32 t4 = (t3 + a1);
    u32 t5 = (t4 + 0x8u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(t5);
    return t5;
}

// DECOMP_FUNC(0x0037d860, 148)
extern "C" u32 __h18_lift_0037d860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037d860");
extern "C" u32 __h18_lift_0037d860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r8 = r1;
    _cfg_wr8((r0 + 0x49u), r1);
    r5 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d8ec; }
    r1 = 0xcccccccdu;
    r0 = (r2) + (0x4u);
    r11 = 0x0u;
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r9 = (r0 >> 2u);
L_0037d88c:;
    r4 = (r5) + (0x110u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r4 + 0x4u));
    r1 = _cfg_rd16((r4 + 0x2u));
    if (!Z) { r6 = 0x0u; }
    if (Z) { r6 = 0xffu; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { r0 = _cfg_rd8((r4 + 0x1u)); }
    r7 = ((r9) & 0xFFFFu);
    if (C) { goto L_0037d8d0; }
    r2 = _cfg_rd8((r4 + 0x1u));
    r10 = _cfg_rd8(r4);
    r2 = (r2) - (r10);
    r0 = (r2) * (r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r0 = (r0) & (0xffu);
L_0037d8d0:;
    _cfg_wr8(r4, r0);
    _cfg_wr8((r4 + 0x1u), r6);
    _cfg_wr16((r4 + 0x2u), r7);
    _cfg_wr16((r4 + 0x4u), r11);
    r5 = _cfg_rd32((r5 + 0x138u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037d88c; }
L_0037d8ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e16c, 132)
extern "C" u32 __h18_lift_0037e16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e16c");
extern "C" u32 __h18_lift_0037e16c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x42199cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    _cfg_wr32(r0, r1);
    r4 = (r0) + (0x54u);
    _cfg_wr8((r0 + 0x5u), r5);
    r0 = r4;
    r0 = __h18_call_002a49d0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
    _cfg_wr8((r4 + 0x19u), r5);
    _cfg_wr16((r4 + 0x1au), r5);
    _cfg_wr16((r4 + 0x1cu), r5);
    _cfg_wr8((r4 + 0x1eu), r5);
    _cfg_wr8((r4 + 0x1fu), r5);
    _cfg_wr16((r4 + 0x20u), r5);
    _cfg_wr16((r4 + 0x22u), r5);
    _cfg_wr8((r4 + 0x24u), r5);
    _cfg_wr8((r4 + 0x25u), r5);
    _cfg_wr16((r4 + 0x26u), r5);
    _cfg_wr16((r4 + 0x28u), r5);
    _cfg_wr8((r4 + 0x2au), r5);
    _cfg_wr8((r4 + 0x2bu), r5);
    _cfg_wr16((r4 + 0x2cu), r5);
    r0 = (r4) - (0x38u);
    _cfg_wr16((r4 + 0x2eu), r5);
    _cfg_wr32((r0 + 0xa4u), r5);
    r4 = (r0) - (0x1cu);
    _cfg_wr32((r0 + 0xa8u), r5);
    r0 = r4;
    r0 = __h18_call_0037e018(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e488, 344)
extern "C" u32 __h18_lift_0037e488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e488");
extern "C" u32 __h18_lift_0037e488(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x5eu));
    sp = (sp) - (0x80u);
    r1 = _cfg_rd32((r4 + 0x68u));
    r5 = (r0) + (0x40u);
    r0 = (sp) + (0x78u);
    r0 = __h18_call_0037b384(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = sp;
    r0 = (sp) + (0x78u);
    r0 = __h18_call_003e66ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e5c8; }
    r0 = _cfg_rd8((r4 + 0x70u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = _cfg_rd32((r4 + 0x74u)); }
    if (Z) { goto L_0037e4f8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0037e4f8; }
    r0 = _cfg_rd32((r4 + 0x74u));
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = 0x3e8u;
    r3 = 0x0u;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r1))); r0 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r6 = r0;
L_0037e4f8:;
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { goto L_0037e5d0; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x2u;
    r2 = 0x37e7b0u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    r3 = r4;
    r1 = r5;
    r0 = __h18_call_0037fce8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_0037e5d0; }
    r1 = _cfg_rd32((r4 + 0x64u));
    r0 = (sp) + (0x78u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x6cu));
    r1 = (r4) + (0x88u);
    r0 = (sp) + (0x78u);
    r0 = __h18_call_003e6f4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0037e5c8; }
    r1 = _cfg_rd8((r4 + 0x8cu));
    r0 = (r5) + (0x90u);
    r0 = __h18_call_00379ea0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x8fu));
    r0 = (r5) + (0x90u);
    r0 = __h18_call_00379e08(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x8du));
    r0 = (r5) + (0x90u);
    r0 = __h18_call_00379e28(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x8eu));
    r0 = (r5) + (0x90u);
    _cfg_wr8((r0 + 0x18u), r1);
    r1 = _cfg_rd8((r4 + 0x90u));
    r0 = (r5) + (0x90u);
    r0 = __h18_call_00235a4c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5du));
    _cfg_wr8((r5 + 0xc9u), r0);
    r1 = _cfg_rd8s((r4 + 0x2eu));
    r0 = _cfg_rd32((r5 + 0x134u));
    r0 = __h18_call_002a2224(r0, r1, r2, r3);
    r3 = r6;
    r2 = (~(0x0u));
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_0037ffec(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x98u), r5);
    _cfg_wr8((r4 + 0x5cu), r0);
L_0037e5c8:;
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0037e5d0:;
    sp = (sp) + (0x80u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
