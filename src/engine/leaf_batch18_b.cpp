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

extern "C" u32 __h18_call_0022e4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e4e8"); // 0x0022e4e8


extern "C" u32 __h18_call_00266d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00266d70"); // 0x00266d70
extern "C" u32 __h18_call_002e05bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e05bc"); // 0x002e05bc



extern "C" u32 __h18_call_0013728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013728c"); // 0x0013728c
extern "C" u32 __h18_call_0013aaf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013aaf0"); // 0x0013aaf0
extern "C" u32 __h18_call_001477bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001477bc"); // 0x001477bc
extern "C" u32 __h18_call_00147930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147930"); // 0x00147930
extern "C" u32 __h18_call_00147b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147b4c"); // 0x00147b4c
extern "C" u32 __h18_call_0014f42c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f42c"); // 0x0014f42c
extern "C" u32 __h18_call_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239c50"); // 0x00239c50
extern "C" u32 __h18_call_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ff0"); // 0x00254ff0
extern "C" u32 __h18_call_00286928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286928"); // 0x00286928
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002ae6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdLoadFile_func_002ae6c8"); // 0x002ae6c8
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002bbcdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbcdc"); // 0x002bbcdc
extern "C" u32 __h18_call_002c0144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0144"); // 0x002c0144
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002e1ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e1ac8"); // 0x002e1ac8
extern "C" u32 __h18_call_0035230c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035230c"); // 0x0035230c
extern "C" u32 __h18_call_00352368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352368"); // 0x00352368
extern "C" u32 __h18_call_0035242c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035242c"); // 0x0035242c
extern "C" u32 __h18_call_00352508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352508"); // 0x00352508
extern "C" u32 __h18_call_00356c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356c48"); // 0x00356c48
extern "C" u32 __h18_call_00356c78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356c78"); // 0x00356c78
extern "C" u32 __h18_call_0035a288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a288"); // 0x0035a288
extern "C" u32 __h18_call_003f73b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f73b8"); // 0x003f73b8


extern "C" u32 camp_func_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00290a4c
extern "C" u32 engine_func_002bd630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd630
extern "C" u32 engine_func_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf85c
extern "C" u32 func_0014699c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014699c
extern "C" u32 func_002b5058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5058
extern "C" u32 func_0037c490(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037c490
extern "C" u32 func_003e6a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6a80
extern "C" u32 func_003f6d54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003f6d54
extern "C" u32 shop_func_00297178(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297178


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002a0640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0640
extern "C" u32 camp_func_003bf674(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003bf674
extern "C" u32 crt_func_001023e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001023e0
extern "C" u32 engine_func_0010fc00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fc00
extern "C" u32 engine_func_002310d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002310d8
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdbcc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_00106d78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00106d78
extern "C" u32 func_00223a18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00223a18
extern "C" u32 func_0025c1dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c1dc
extern "C" u32 nn_sdk_func_0010fed8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fed8
extern "C" u32 script_vm_func_002458d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002458d4
extern "C" u32 script_vm_func_0024ecc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ecc0
extern "C" u32 script_vm_func_00255398(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00255398
extern "C" u32 script_vm_func_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dbfc
extern "C" u32 script_vm_func_002899c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002899c4
extern "C" u32 script_vm_func_00295780(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295780
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a63f8


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" __attribute__((pcs("aapcs"))) u32 AsdLoadFile_func_002ae6c8(
    const char* name, u32* out_status, u32 flags, void* owner, f32 scale, u32 size);
extern "C" void AsdSequence_func_002c59b8();
extern "C" void camp_func_0022e4e8();
extern "C" void camp_func_002c0144();
extern "C" void engine_func_00266d70();
extern "C" uint32_t engine_func_00286928(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void engine_func_002c5e3c();
extern "C" void func_0013728c();
extern "C" void func_0013aaf0();
extern "C" void func_001477bc();
extern "C" void func_00147930();
extern "C" void func_00147b4c();
extern "C" void func_0014f42c();
extern "C" void func_002a6d94();
extern "C" void func_002a7094();
extern "C" void func_002e05bc();
extern "C" void func_002e1ac8();
extern "C" void func_0035230c();
extern "C" void func_00352368();
extern "C" void func_0035242c();
extern "C" void func_00352508();
extern "C" void func_00356c48();
extern "C" void func_00356c78();
extern "C" void func_0035a288();
extern "C" void func_003f73b8();
extern "C" void nn_sdk_func_00239c50();
extern "C" void nn_sdk_func_002bbcdc();
extern "C" void script_vm_func_002b66ec();
extern "C" void ui_func_00254ff0();
extern "C" void ui_func_002c0b94();

// DECOMP_FUNC(0x00398b3c, 28)
extern "C" u32 func_00398b3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = shop_func_00297178(a0, 0x9u, a2, a3);
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x003bb570, 28)
extern "C" u32 ui_func_003bb570(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a63f8(0x2au, 0x0u, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003bf77c, 28)
extern "C" u32 ui_func_003bf77c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = ui_func_00282b94(t0, a0, 0u, 0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003e7324, 28)
extern "C" u32 func_003e7324(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_003e6a80(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x003f74e0, 28)
extern "C" u32 __h18_lift_003f74e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f74e0");
extern "C" u32 __h18_lift_003f74e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = _cfg_rd32(r1);
    r3 = r2;
    r2 = sp;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_003f73b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001023c0, 32)
extern "C" u32 crt_func_001023c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = nn_sdk_func_0010fed8(a0, a1, a2, a3);
    u32 t1 = func_00106d78(0x0u, 0u, 0u, 0u);
    u32 t2 = crt_func_001023e0(0x0u, 0u, 0u, 0u);
    u32 t3 = engine_func_0010fc00(t2, 0u, 0u, 0u);
    return t3;
}

// DECOMP_FUNC(0x00111aa0, 32)
extern "C" u32 engine_func_00111aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002bf85c(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00121890, 32)
extern "C" u32 func_00121890(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b5058(a0, a1, a2, a3);
    u32 t1 = (a0 + 0xb4u);
    u32 t2 = func_002b5058(t1, 0u, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0x18du)) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001376a4, 32)
extern "C" u32 __h18_lift_001376a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001376a4");
extern "C" u32 __h18_lift_001376a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    lr = (sp) + (0x18u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_0013aaf0(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014293c, 32)
extern "C" u32 __h18_lift_0014293c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0014293c");
extern "C" u32 __h18_lift_0014293c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    lr = (sp) + (0x18u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_00147b4c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014295c, 32)
extern "C" u32 __h18_lift_0014295c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0014295c");
extern "C" u32 __h18_lift_0014295c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    lr = (sp) + (0x20u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_001477bc(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014297c, 32)
extern "C" u32 __h18_lift_0014297c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0014297c");
extern "C" u32 __h18_lift_0014297c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    lr = (sp) + (0x20u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_00147930(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00145e7c, 32)
extern "C" u32 __h18_lift_00145e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00145e7c");
extern "C" u32 __h18_lift_00145e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = __h18_call_002bbcdc(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_0014f42c(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d210, 32)
extern "C" u32 __h18_lift_0014d210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d210");
extern "C" u32 __h18_lift_0014d210(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x1u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00152054, 32)
extern "C" u32 __h18_lift_00152054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152054");
extern "C" u32 __h18_lift_00152054(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001557bc, 32)
extern "C" u32 __h18_lift_001557bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001557bc");
extern "C" u32 __h18_lift_001557bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x1u;
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019203c, 32)
extern "C" u32 __h18_lift_0019203c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0019203c");
extern "C" u32 __h18_lift_0019203c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x0u;
    _cfg_wr8(sp, r0);
    r2 = 0x1u;
    r1 = sp;
    r0 = 0x17u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c34ac, 32)
extern "C" u32 engine_func_001c34ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_002a0640(t0, 0x0u, 0x3cu, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001d3a9c, 32)
extern "C" u32 __h18_lift_001d3a9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001d3a9c");
extern "C" u32 __h18_lift_001d3a9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00266d70(r0, r1, r2, r3);
    s[1] = s[0];
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    r0 = __h18_call_002e05bc(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f5e18, 32)
extern "C" u32 __h18_lift_001f5e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f5e18");
extern "C" u32 __h18_lift_001f5e18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0x15u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fc4d4, 32)
extern "C" u32 engine_func_001fc4d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002899c4(t0, 0x1u, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0020ea60, 32)
extern "C" u32 engine_func_0020ea60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002899c4(t0, 0x0u, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00220c3c, 32)
extern "C" u32 func_00220c3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0024ecc0(a0, 0x0u, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    return t1;
}

// DECOMP_FUNC(0x0022a5d8, 32)
extern "C" u32 __h18_lift_0022a5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5d8");
extern "C" u32 __h18_lift_0022a5d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00254ff0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x208u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_0022a5f4; }
L_0022a5f4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00231b54, 32)
extern "C" u32 __h18_lift_00231b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231b54");
extern "C" u32 __h18_lift_00231b54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r3 = 0xf0u;
    r2 = 0x140u;
    r1 = r0;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_002c0144(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025506c, 32)
extern "C" u32 __h18_lift_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c");
extern "C" u32 __h18_lift_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r12 = 0x0u;
    r4 = _cfg_rd32((sp + 0x10u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_00286928(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00269e34, 32)
extern "C" u32 __h18_lift_00269e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00269e34");
extern "C" u32 __h18_lift_00269e34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0 >> 10u);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273bdc, 32)
extern "C" u32 __h18_lift_00273bdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bdc");
extern "C" u32 __h18_lift_00273bdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (r0) + (0x24800u);
    r0 = (r0) + (0x384u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002854ec, 32)
extern "C" u32 __h18_lift_002854ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002854ec");
extern "C" u32 __h18_lift_002854ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x1cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287adc, 32)
extern "C" u32 script_vm_func_00287adc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x202u)));
    u32 t3 = (t2 & 0x2u);
    u32 t4 = (t3 >> 0x1u);
    return t4;
}

// DECOMP_FUNC(0x00295fac, 32)
extern "C" u32 __h18_lift_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac");
extern "C" u32 __h18_lift_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    r1 = 0x1u;
    r0 = (r0) & (((r4 >= 32u) ? 0u : (r1 << (r4 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00297704, 32)
extern "C" __attribute__((minsize)) u32 script_vm_func_00297704(
    const char* name, u32* out_status, u32 flags, u32 /* ignored_r3 */) {
    asm volatile("" : : : "r9", "r10");
    return AsdLoadFile_func_002ae6c8(name, out_status, flags, nullptr, 0.0f, 4);
}

// DECOMP_FUNC(0x00299064, 32)
extern "C" u32 script_vm_func_00299064(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x200u)));
    u32 t3 = (t2 & 0x2u);
    u32 t4 = (t3 >> 0x1u);
    return t4;
}

// DECOMP_FUNC(0x0029909c, 32)
extern "C" u32 script_vm_func_0029909c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x7u)));
    u32 t2 = (t1 & 0x2u);
    u32 t3 = (t2 >> 0x1u);
    return t3;
}

// DECOMP_FUNC(0x002990bc, 32)
extern "C" u32 script_vm_func_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x200u)));
    u32 t3 = (t2 & 0x8u);
    u32 t4 = (t3 >> 0x3u);
    return t4;
}

// DECOMP_FUNC(0x002b3378, 32)
extern "C" u32 func_002b3378(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x18u);
    u32 t1 = func_0014699c(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x54u)));
    u32 t3 = (t2 - 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x54u)) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x002b67c0, 32)
extern "C" u32 __h18_lift_002b67c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67c0");
extern "C" u32 __h18_lift_002b67c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r12 = 0x4u;
    r4 = _cfg_rd32((sp + 0x10u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002ae6c8(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c4afc, 32)
extern "C" u32 __h18_lift_002c4afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c4afc");
extern "C" u32 __h18_lift_002c4afc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d298c, 32)
extern "C" u32 engine_func_002d298c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (static_cast<s32>(a0) < static_cast<s32>(0x40u)) ? ((t0 + a0)) : (t0);
    if (static_cast<s32>(a0) < static_cast<s32>(0x40u)) { *reinterpret_cast<u8*>((t1 + 0xbd8u)) = static_cast<u8>(a1); }
    return t1;
}

// DECOMP_FUNC(0x002fffcc, 32)
extern "C" u32 engine_func_002fffcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    u32 t2 = script_vm_func_00295780(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b448, 32)
extern "C" u32 ui_func_0030b448(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x9c0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b558, 32)
extern "C" u32 script_vm_func_0030b558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0027dbfc(a0, a1, a2, a3);
    u32 t1 = (t0 == 0x4u) ? (0x1u) : (t0);
    u32 t2 = (t0 != 0x4u) ? (0x0u) : (t1);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b624, 32)
extern "C" u32 engine_func_0030b624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = script_vm_func_002458d4(t1, 0u, 0u, 0u);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312614, 32)
extern "C" u32 battle_func_00312614(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0025c1dc(a0, a1, a2, a3);
    u32 t1 = (t0 >= 0xe10u) ? (0x1u) : (t0);
    u32 t2 = (t0 < 0xe10u) ? (0x0u) : (t1);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031872c, 32)
extern "C" u32 engine_func_0031872c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_00255398(t0, 0x3u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00318a14, 32)
extern "C" u32 battle_func_00318a14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_003bf674(a0, a1, a2, a3);
    u32 t1 = func_00223a18(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0033424c, 32)
extern "C" u32 __h18_lift_0033424c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033424c");
extern "C" u32 __h18_lift_0033424c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x72u));
    r2 = 0x1u;
    r1 = (r1) | (((r4 >= 32u) ? 0u : (r2 << (r4 & 31u))));
    _cfg_wr16((r0 + 0x72u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b570, 32)
extern "C" u32 __h18_lift_0033b570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b570");
extern "C" u32 __h18_lift_0033b570(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0033b578:;
    r0 = r4;
    r0 = __h18_call_002e1ac8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0033b578; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00349758, 32)
extern "C" u32 func_00349758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = engine_func_002bdbcc(t0, a1, a2, a3);
    u32 t2 = engine_func_002bdbcc(a0, 0u, 0u, 0u);
    return a0;
}

// DECOMP_FUNC(0x00351d60, 32)
extern "C" u32 func_00351d60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = func_003f6d54(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x00352288, 32)
extern "C" u32 __h18_lift_00352288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352288");
extern "C" u32 __h18_lift_00352288(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    lr = (sp) + (0x10u);
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_0035230c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003522a8, 32)
extern "C" u32 __h18_lift_003522a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522a8");
extern "C" u32 __h18_lift_003522a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    lr = (sp) + (0x10u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_00352368(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003522c8, 32)
extern "C" u32 __h18_lift_003522c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522c8");
extern "C" u32 __h18_lift_003522c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    lr = (sp) + (0x18u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_0035242c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003522ec, 32)
extern "C" u32 __h18_lift_003522ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522ec");
extern "C" u32 __h18_lift_003522ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x10u);
    lr = (sp) + (0x18u);
    { u32 _b = lr;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_00352508(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003563a4, 32)
extern "C" u32 __h18_lift_003563a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003563a4");
extern "C" u32 __h18_lift_003563a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_00356c78(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003563c4, 32)
extern "C" u32 __h18_lift_003563c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003563c4");
extern "C" u32 __h18_lift_003563c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_00356c48(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a2c4, 32)
extern "C" u32 __h18_lift_0035a2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a2c4");
extern "C" u32 __h18_lift_0035a2c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x0u;
    _cfg_wr8(sp, r0);
    r0 = sp;
    r0 = __h18_call_0035a288(r0, r1, r2, r3);
    r0 = _cfg_rd8(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00374240, 32)
extern "C" u32 __h18_lift_00374240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00374240");
extern "C" u32 __h18_lift_00374240(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r12 = (sp) + (0x18u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_0013728c(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e834, 32)
extern "C" u32 func_0037e834(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bd630(a0, a1, a2, a3);
    u32 t1 = (a0 + 0x50u);
    u32 t2 = func_0037c490(t0, t1, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x0037f8c0, 32)
extern "C" u32 func_0037f8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bd630(a0, a1, a2, a3);
    u32 t1 = (a0 + 0x50u);
    u32 t2 = func_0037c490(t0, t1, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x00381cd0, 32)
extern "C" u32 engine_func_00381cd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x9u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x0u);
    u32 t0 = camp_func_00290a4c(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x0038a164, 32)
extern "C" u32 __h18_lift_0038a164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038a164");
extern "C" u32 __h18_lift_0038a164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = 0xcu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr8((r0 + 0xdu), r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038a344, 32)
extern "C" u32 __h18_lift_0038a344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038a344");
extern "C" u32 __h18_lift_0038a344(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = 0x10u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr8((r0 + 0xdu), r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039ff40, 32)
extern "C" u32 func_0039ff40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t1 - t0);
    return t2;
}

// DECOMP_FUNC(0x003a0274, 32)
extern "C" u32 func_003a0274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t0 - t1);
    return t2;
}

// DECOMP_FUNC(0x003a65c4, 32)
extern "C" u32 func_003a65c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t0 - t1);
    return t2;
}

// DECOMP_FUNC(0x003a6718, 32)
extern "C" u32 func_003a6718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t0 - t1);
    return t2;
}
