#include "types.h"

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif


extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8


extern "C" u32 btlTalkBustUp_func_002959c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002959c4
extern "C" u32 camp_func_0028c13c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c13c
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 engine_func_00117504(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00117504
extern "C" u32 engine_func_001182dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001182dc
extern "C" u32 engine_func_00118848(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00118848
extern "C" u32 engine_func_00124714(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00124714
extern "C" u32 engine_func_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b96f0
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002fb1f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fb1f8
extern "C" u32 engine_func_0036072c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036072c
extern "C" u32 func_0022c780(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022c780
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_0036a7b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a7b8
extern "C" u32 script_vm_func_00252630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00252630
extern "C" u32 script_vm_func_00256364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256364
extern "C" u32 script_vm_func_002563d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002563d4
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002b8b70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b70
extern "C" u32 script_vm_func_002bc210(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bc210
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002d7f0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d7f0c
extern "C" u32 ui_func_002df484(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002df484


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.

// DECOMP_FUNC(0x003b00a8, 12)
extern "C" u32 func_003b00a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003b0164, 12)
extern "C" u32 func_003b0164(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003b0388, 12)
extern "C" u32 func_003b0388(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003b0564, 12)
extern "C" u32 func_003b0564(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0010b7d4, 16)
extern "C" u32 func_0010b7d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_001182dc(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x0010b7e4, 16)
extern "C" u32 func_0010b7e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00117504(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x0010d224, 16)
extern "C" u32 func_0010d224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00118848(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x00118838, 16)
extern "C" u32 engine_func_00118838(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00124714(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x00126084, 16)
extern "C" u32 ui_func_00126084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0x8cu)));
    return t1;
}

// DECOMP_FUNC(0x001260a8, 16)
extern "C" u32 ui_func_001260a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x00126220, 16)
extern "C" u32 ui_func_00126220(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0x94u)));
    return t1;
}

// DECOMP_FUNC(0x00126628, 16)
extern "C" u32 ui_func_00126628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x38u)));
    return t1;
}

// DECOMP_FUNC(0x00126638, 16)
extern "C" u32 ui_func_00126638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    return t1;
}

// DECOMP_FUNC(0x001eb70c, 16)
extern "C" u32 __h18_lift_001eb70c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001eb70c");
extern "C" u32 __h18_lift_001eb70c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r0 + 0x3cu));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed510, 16)
extern "C" u32 func_001ed510(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002bc210(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0022ebbc, 16)
extern "C" u32 script_vm_func_0022ebbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a8a08(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x0026fbc0, 16)
extern "C" u32 script_vm_func_0026fbc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x20u)));
    return t1;
}

// DECOMP_FUNC(0x002857e4, 16)
extern "C" u32 script_vm_func_002857e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x3u)));
    return t1;
}

// DECOMP_FUNC(0x0028d5b4, 16)
extern "C" u32 camp_func_0028d5b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x2au)));
    return t1;
}

// DECOMP_FUNC(0x002b74b4, 16)
extern "C" u32 ui_func_002b74b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x002b755c, 16)
extern "C" u32 ui_func_002b755c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x002bd3ec, 16)
extern "C" u32 script_vm_func_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4cu);
    return t1;
}

// DECOMP_FUNC(0x002c1de4, 16)
extern "C" u32 script_vm_func_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002b96f0(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return t1;
}

// DECOMP_FUNC(0x002f7684, 16)
extern "C" u32 func_002f7684(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00252630(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002faf3c, 16)
extern "C" u32 script_vm_func_002faf3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    return t1;
}

// DECOMP_FUNC(0x002fccd4, 16)
extern "C" u32 func_002fccd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002d7f0c(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x0030a868, 16)
extern "C" u32 script_vm_func_0030a868(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b8b70(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0030a97c, 16)
extern "C" u32 script_vm_func_0030a97c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00256364(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b5d8, 16)
extern "C" u32 func_0030b5d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0028c13c(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b5e8, 16)
extern "C" u32 ui_func_0030b5e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = btlTalkBustUp_func_002959c4(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x003112a4, 16)
extern "C" u32 script_vm_func_003112a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002563d4(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0031ec8c, 16)
extern "C" u32 func_0031ec8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002df484(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x00322ce0, 16)
extern "C" u32 engine_func_00322ce0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002fb1f8(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x003341e4, 16)
extern "C" u32 script_vm_func_003341e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x2cu)));
    return t1;
}

// DECOMP_FUNC(0x0033426c, 16)
extern "C" u32 script_vm_func_0033426c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x1cu)));
    return t1;
}

// DECOMP_FUNC(0x0033427c, 16)
extern "C" u32 script_vm_func_0033427c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x1eu)));
    return t1;
}

// DECOMP_FUNC(0x00343c8c, 16)
extern "C" u32 func_00343c8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1au)));
    return t1;
}

// DECOMP_FUNC(0x00343c9c, 16)
extern "C" u32 func_00343c9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x16u)));
    return t1;
}

// DECOMP_FUNC(0x00343cd4, 16)
extern "C" u32 func_00343cd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x14u)));
    return t1;
}

// DECOMP_FUNC(0x00343e00, 16)
extern "C" u32 func_00343e00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x18u)));
    return t1;
}

// DECOMP_FUNC(0x00351d38, 16)
extern "C" u32 func_00351d38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0036072c(a0, a1, a2, a3);
    u32 t1 = (t0 ^ 0x1u);
    return t1;
}

// DECOMP_FUNC(0x003e5214, 16)
extern "C" u32 func_003e5214(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0036a7b8(a1, a1, a2, a3);
    return t0;
}
