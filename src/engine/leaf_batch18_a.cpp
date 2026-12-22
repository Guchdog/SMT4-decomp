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


extern "C" u32 __h18_call_00128d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128d08"); // 0x00128d08
extern "C" u32 __h18_call_00236834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236834"); // 0x00236834
extern "C" u32 __h18_call_002b0434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdFile_func_002b0434"); // 0x002b0434


extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 func_0014150c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014150c
extern "C" u32 func_0014d26c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d26c
extern "C" u32 func_0014d284(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d284
extern "C" u32 func_003f6228(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003f6228
extern "C" u32 ui_func_00138f44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138f44
extern "C" u32 ui_func_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269cb8


extern "C" u32 AsdCamera_func_00310124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00310124
extern "C" u32 WhisperEffect_func_002f6734(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f6734
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002931cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002931cc
extern "C" u32 battle_func_002b087c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b087c
extern "C" u32 battle_func_00336e20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00336e20
extern "C" u32 camp_func_0021e054(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0021e054
extern "C" u32 camp_func_002347f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002347f4
extern "C" u32 camp_func_0025c294(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c294
extern "C" u32 camp_func_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028fde4
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 camp_func_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a1c
extern "C" u32 camp_func_002c85d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c85d4
extern "C" u32 camp_func_002ed404(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ed404
extern "C" u32 engine_func_00263e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00263e60
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002c3290(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3290
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002c60ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c60ec
extern "C" u32 engine_func_00348c20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00348c20
extern "C" u32 engine_func_00395024(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00395024
extern "C" u32 func_0011059c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011059c
extern "C" u32 func_0018bfd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0018bfd8
extern "C" u32 func_0020fde0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0020fde0
extern "C" u32 func_00223a18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00223a18
extern "C" u32 func_00262664(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262664
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_002a7094(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7094
extern "C" u32 func_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5b38
extern "C" u32 func_002c3618(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3618
extern "C" u32 func_002c3714(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3714
extern "C" u32 func_003369f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003369f8
extern "C" u32 func_00354e14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00354e14
extern "C" u32 func_00354e70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00354e70
extern "C" u32 script_vm_func_0024de30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024de30
extern "C" u32 script_vm_func_002562e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002562e4
extern "C" u32 script_vm_func_0026fca0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026fca0
extern "C" u32 script_vm_func_00273610(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00273610
extern "C" u32 script_vm_func_0027d67c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027d67c
extern "C" u32 script_vm_func_00285f14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00285f14
extern "C" u32 script_vm_func_00290694(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00290694
extern "C" u32 script_vm_func_00292e94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292e94
extern "C" u32 script_vm_func_00295fcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295fcc
extern "C" u32 script_vm_func_0029c178(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c178
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 script_vm_func_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e2c
extern "C" u32 script_vm_func_00334064(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00334064
extern "C" u32 script_vm_func_00381cf0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00381cf0
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" void AsdFile_func_002b0434();
extern "C" void func_00128d08();
extern "C" void func_00236834();

// DECOMP_FUNC(0x00128e50, 20)
extern "C" u32 func_00128e50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b5b38(a0, a1, a2, a3);
    return t0;
}

// DECOMP_FUNC(0x001dc7a0, 20)
extern "C" u32 battle_func_001dc7a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0018bfd8(a0, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001fa3f4, 20)
extern "C" u32 battle_func_001fa3f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0025c294(a0, a1, a2, a3);
    u32 t1 = battle_func_002b087c(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x2u)));
    return t2;
}

// DECOMP_FUNC(0x0022109c, 20)
extern "C" u32 script_vm_func_0022109c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00292e94(a0, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e4298, 20)
extern "C" u32 ui_func_002e4298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = battle_func_00336e20(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fe8e4, 20)
extern "C" u32 func_002fe8e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0021e054(a0, a1, a2, a3);
    u32 t1 = camp_func_002c85d4(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00311098, 20)
extern "C" u32 camp_func_00311098(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a8a1c(a0, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00311328, 20)
extern "C" u32 script_vm_func_00311328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00290694(a0, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031133c, 20)
extern "C" u32 battle_func_0031133c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c60ec(a0, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001ab87c, 24)
extern "C" u32 engine_func_001ab87c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_00295fcc(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001eb410, 24)
extern "C" u32 func_001eb410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00354e70(a0, a1, a2, a3);
    u32 t1 = func_002c3714(t0, 0u, 0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x001ed3b0, 24)
extern "C" u32 engine_func_001ed3b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00395024(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00201678, 24)
extern "C" u32 engine_func_00201678(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0027d67c(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002211fc, 24)
extern "C" u32 engine_func_002211fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = func_00223a18(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00222198, 24)
extern "C" u32 battle_func_00222198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0024de30(0x4u, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00263e48, 24)
extern "C" u32 camp_func_00263e48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002c5e2c(a0, a1, a2, a3);
    u32 t1 = AsdCamera_func_00310124(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((t1 + 0x14u)) = static_cast<u32>(t0);
    return t1;
}

// DECOMP_FUNC(0x002d8854, 24)
extern "C" u32 battle_func_002d8854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0024de30(0x5u, a1, a2, a3);
    u32 t1 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002d8d90, 24)
extern "C" u32 engine_func_002d8d90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_00273610(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dc004, 24)
extern "C" u32 script_vm_func_002dc004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x2au)));
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dc01c, 24)
extern "C" u32 script_vm_func_002dc01c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x76u)));
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dc034, 24)
extern "C" u32 script_vm_func_002dc034(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x2cu)));
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dc04c, 24)
extern "C" u32 engine_func_002dc04c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_002ed404(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e28e8, 24)
extern "C" u32 battle_func_002e28e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002892a0(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xfbcu)));
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e40e4, 24)
extern "C" u32 camp_func_002e40e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a8a08(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ee9b0, 24)
extern "C" u32 ui_func_002ee9b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = WhisperEffect_func_002f6734(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ef274, 24)
extern "C" u32 engine_func_002ef274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0026fca0(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7b9c, 24)
extern "C" u32 script_vm_func_002f7b9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = func_00262664(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7bb4, 24)
extern "C" u32 script_vm_func_002f7bb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x1eu)));
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030a98c, 24)
extern "C" u32 engine_func_0030a98c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002562e4(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x003125fc, 24)
extern "C" u32 ui_func_003125fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = func_003369f8(t0, 0u, 0u, 0u);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0010541c, 28)
extern "C" u32 func_0010541c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0011059c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    return t1;
}

// DECOMP_FUNC(0x0012f4d0, 28)
extern "C" u32 engine_func_0012f4d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(a1);
    u32 t0 = func_0014150c(a1, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x108u)) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x0013924c, 28)
extern "C" u32 __h18_lift_0013924c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013924c");
extern "C" u32 __h18_lift_0013924c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = sp;
    r0 = __h18_call_00128d08(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00141924, 28)
extern "C" u32 engine_func_00141924(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_0014d26c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00141968, 28)
extern "C" u32 engine_func_00141968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_0014d284(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00155bbc, 28)
extern "C" u32 __h18_lift_00155bbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155bbc");
extern "C" u32 __h18_lift_00155bbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r5 = r3;
    r0 = __h18_call_002b0434(r0, r1, r2, r3);
    r2 = (r0) + (0x130u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00193b28, 28)
extern "C" u32 engine_func_00193b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c3290(a0, a1, a2, a3);
    u32 t1 = func_0020fde0(0x0u, 0u, 0u, 0u);
    u32 t2 = (t0 * t1);
    return t2;
}

// DECOMP_FUNC(0x001ab860, 28)
extern "C" u32 engine_func_001ab860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002bf9e8(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001eb3f4, 28)
extern "C" u32 func_001eb3f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002c3618(a0, a1, a2, a3);
    u32 t1 = func_00354e14(t0, 0u, 0u, 0u);
    u32 t2 = func_002c3714(t1, 0u, 0u, 0u);
    return t1;
}

// DECOMP_FUNC(0x001f7208, 28)
extern "C" u32 func_001f7208(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00269cb8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x2cu)));
    u32 t2 = (t0 + t1);
    *reinterpret_cast<u32*>((a0 + 0x2cu)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x0020ea44, 28)
extern "C" u32 engine_func_0020ea44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002c0ba8(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002143b0, 28)
extern "C" u32 engine_func_002143b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = engine_func_00348c20(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00221d08, 28)
extern "C" u32 script_vm_func_00221d08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    u32 t2 = (t1 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00255050, 28)
extern "C" u32 script_vm_func_00255050(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (t0 + a0);
    u32 t2 = (t1 + 0xe00u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s8*>((t2 + 0x14u)));
    return t3;
}

// DECOMP_FUNC(0x0027ebe4, 28)
extern "C" u32 camp_func_0027ebe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x2e8u);
    u32 t1 = camp_func_002347f4(t0, a1, a2, a3);
    u32 t2 = (t1 - 0x34u);
    u32 t3 = engine_func_00263e60(t2, 0u, 0u, 0u);
    u32 t4 = (t3 - 0x2b4u);
    return t4;
}

// DECOMP_FUNC(0x002904d0, 28)
extern "C" u32 script_vm_func_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x800u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x40u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002c3b00, 28)
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00138f44(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002cfbe0, 28)
extern "C" u32 battle_func_002cfbe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002931cc(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbfe8, 28)
extern "C" u32 engine_func_002dbfe8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_0028fde4(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002de95c, 28)
extern "C" u32 func_002de95c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00269cb8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x2cu)));
    u32 t2 = (t0 + t1);
    *reinterpret_cast<u32*>((a0 + 0x2cu)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x002e2900, 28)
extern "C" u32 engine_func_002e2900(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c583c(0x0u, a1, a2, a3);
    u32 t1 = battle_func_0028df54(0x64u, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3e98, 28)
extern "C" u32 ui_func_002e3e98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xc6u)));
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f5004, 28)
extern "C" u32 engine_func_002f5004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s16>(t0));
    u32 t2 = script_vm_func_00285f14(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f5fe4, 28)
extern "C" u32 engine_func_002f5fe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s16>(t0));
    u32 t2 = script_vm_func_00334064(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030051c, 28)
extern "C" u32 engine_func_0030051c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = script_vm_func_0029c178(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030a960, 28)
extern "C" u32 engine_func_0030a960(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_00381cf0(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b42c, 28)
extern "C" u32 ui_func_0030b42c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xcau)));
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b644, 28)
extern "C" u32 ui_func_0030b644(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x2200u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0x5au)));
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031256c, 28)
extern "C" u32 ui_func_0031256c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4900u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0x68u)));
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312588, 28)
extern "C" u32 ui_func_00312588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4900u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0x6au)));
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00334110, 28)
extern "C" u32 script_vm_func_00334110(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1cu)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1eu)));
    *reinterpret_cast<u16*>((t0 + 0x2au)) = static_cast<u16>(t1);
    *reinterpret_cast<u16*>((t0 + 0x2cu)) = static_cast<u16>(t2);
    return t0;
}

// DECOMP_FUNC(0x0034f260, 28)
extern "C" u32 func_0034f260(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = func_003f6228(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00361350, 28)
extern "C" u32 engine_func_00361350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c4b30(a0, 0xe30u, a2, a3);
    *reinterpret_cast<u16*>(a0) = static_cast<u16>(0x2u);
    return 0x2u;
}

// DECOMP_FUNC(0x00366a3c, 28)
extern "C" u32 __h18_lift_00366a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366a3c");
extern "C" u32 __h18_lift_00366a3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(sp, r1);
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00367240, 28)
extern "C" u32 __h18_lift_00367240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00367240");
extern "C" u32 __h18_lift_00367240(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(sp, r1);
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00389910, 28)
extern "C" u32 func_00389910(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002a7094(a0, 0xcu, a1, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0xdu)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00389fd0, 28)
extern "C" u32 func_00389fd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002a7094(a0, 0x10u, a1, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0xdu)))) : (t0);
    return t1;
}
