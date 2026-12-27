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
extern "C" u32 __h18_call_003f8c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8c24"); // 0x003f8c24


extern "C" u32 __h18_call_001455ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001455ec"); // 0x001455ec
extern "C" u32 __h18_call_002c2be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2be8"); // 0x002c2be8


extern "C" u32 __h18_call_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8"); // 0x002acbd8


extern "C" u32 __h18_call_002a3438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3438"); // 0x002a3438
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8



extern "C" u32 __h18_call_00118488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdProcess_func_00118488"); // 0x00118488
extern "C" u32 __h18_call_001372d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001372d8"); // 0x001372d8
extern "C" u32 __h18_call_0015e7c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015e7c0"); // 0x0015e7c0
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_00262bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00262bcc"); // 0x00262bcc
extern "C" u32 __h18_call_002705f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002705f4"); // 0x002705f4
extern "C" u32 __h18_call_0028c920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0028c920"); // 0x0028c920
extern "C" u32 __h18_call_0028d5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d5c4"); // 0x0028d5c4
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00298a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298a74"); // 0x00298a74
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002b4a0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4a0c"); // 0x002b4a0c
extern "C" u32 __h18_call_002b5a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5a1c"); // 0x002b5a1c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbd40"); // 0x002bbd40
extern "C" u32 __h18_call_002bc3c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bc3c8"); // 0x002bc3c8
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_00346db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdPrimRenderData_func_00346db0"); // 0x00346db0
extern "C" u32 __h18_call_003972c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003972c8"); // 0x003972c8


extern "C" u32 AsdTexture_func_002bd730(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd730
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae4c4
extern "C" u32 camp_func_002b4854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4854
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002bd630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd630
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0bcc
extern "C" u32 func_00151d94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00151d94
extern "C" u32 func_002b7770(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b7770
extern "C" u32 nn_sdk_func_003f6188(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003f6188
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98


extern "C" u32 Npc2d_func_002fdfb8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fdfb8
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 battle_func_002b087c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b087c
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022a0c4
extern "C" u32 camp_func_0022e58c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022e58c
extern "C" u32 engine_func_00131308(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00131308
extern "C" u32 engine_func_001419bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001419bc
extern "C" u32 engine_func_0028949c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028949c
extern "C" u32 engine_func_00289628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289628
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002df524(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002df524
extern "C" u32 engine_func_002e84f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e84f0
extern "C" u32 engine_func_003da814(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003da814
extern "C" u32 engine_func_003dad58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dad58
extern "C" u32 engine_func_003dba08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dba08
extern "C" u32 engine_func_003dc8b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dc8b8
extern "C" u32 script_vm_func_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e78
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae650
extern "C" u32 ui_func_00259d88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259d88
extern "C" u32 ui_func_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026f0d8
extern "C" u32 ui_func_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dca0
extern "C" u32 ui_func_002b902c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b902c
extern "C" u32 ui_func_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bffbc
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" void AsdPrimRenderData_func_00346db0();
extern "C" void AsdProcess_func_00118488();
extern "C" void AsdTMTexTable_func_002c5b04();
extern "C" void battle_func_002bc3c8();
extern "C" void camp_func_0028d5c4();
extern "C" void camp_func_00298a74();
extern "C" void effParts_func_0028c920();
extern "C" void engine_func_001455ec();
extern "C" void engine_func_0015e7c0();
extern "C" void engine_func_002acbd8();
extern "C" void engine_func_002c2b1c();
extern "C" void engine_func_002c2be8();
extern "C" void engine_func_002c41e8();
extern "C" void engine_func_002c4360();
extern "C" void engine_func_002c5ab8();
extern "C" void engine_func_002c5e3c();
extern "C" void func_001372d8();
extern "C" void func_0023a24c();
extern "C" void func_002a3438();
extern "C" void func_002a6d94();
extern "C" void func_002b4a0c();
extern "C" void func_002b5a1c();
extern "C" void func_002bbd40();
extern "C" void func_003972c8();
extern "C" void func_003f8c24();
extern "C" s32 script_vm_func_0019dfbc(void* work);
extern "C" void script_vm_func_00262bcc();
extern "C" void script_vm_func_002705f4();
extern "C" void script_vm_func_002b66ec();

// DECOMP_FUNC(0x0025bcf0, 44)
extern "C" u32 __h18_lift_0025bcf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bcf0");
extern "C" u32 __h18_lift_0025bcf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xdcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0xdcu);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    _cfg_wr32((r1 + 0x104u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0025bd1c, 44)
extern "C" u32 __h18_lift_0025bd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bd1c");
extern "C" u32 __h18_lift_0025bd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xccu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0xccu);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    _cfg_wr32((r1 + 0x100u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0025c524, 44)
extern "C" u32 battle_func_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = ui_func_00259d88(a0, 0u, 0u, 0u);
    *reinterpret_cast<u8*>((t0 + 0x3du)) = static_cast<u8>(a1);
    *reinterpret_cast<u32*>((t0 + 0x40u)) = static_cast<u32>(0x2u);
    return 0x2u;
}

// DECOMP_FUNC(0x002705c8, 44)
extern "C" u32 __h18_lift_002705c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002705c8");
extern "C" u32 __h18_lift_002705c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_002705f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r1) + (r5); }
    if (!Z) { _cfg_wr8((r0 + 0xe14u), r4); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002961cc, 44)
extern "C" u32 script_vm_func_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x9u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = (static_cast<s32>(a0) < static_cast<s32>(0x63u)) ? ((t1 + (a0 << 0x2u))) : (t1);
    u32 t3 = (static_cast<s32>(a0) >= static_cast<s32>(0x63u)) ? (0x0u) : (t2);
    u32 t4 = (static_cast<s32>(a0) < static_cast<s32>(0x63u)) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t3 - 0x4u)))) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002a7144, 44)
extern "C" u32 engine_func_002a7144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = AsdTexture_func_002bd730(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    u32 t3 = (t2 | 0x4u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(t3);
    return 0x1u;
}

// DECOMP_FUNC(0x002bb774, 44)
extern "C" u32 __h18_lift_002bb774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb774");
extern "C" u32 __h18_lift_002bb774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r3 = 0x0u;
    r1 = (sp) + (0x8u);
    r0 = 0x7u;
    r2 = 0x4u;
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0x4u), r3);
    r0 = __h18_call_002b5a1c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bfc88, 44)
extern "C" u32 __h18_lift_002bfc88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bfc88");
extern "C" u32 __h18_lift_002bfc88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002bc3c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = _cfg_rd32((r4 + 0x24u));
    { u32 _a = (r4 + 0x14u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_001372d8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c0efc, 44)
extern "C" u32 __h18_lift_002c0efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0efc");
extern "C" u32 __h18_lift_002c0efc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r0 = 0x4u;
    r3 = r1;
    r2 = r1;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = __h18_call_002b5a1c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c4c00, 44)
extern "C" u32 __h18_lift_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00");
extern "C" u32 __h18_lift_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    lr = (sp) + (0x4u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r12 = 0x0u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00118488(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4008, 44)
extern "C" u32 ui_func_002e4008(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x4a0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = (t3 | 0x100000u);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(t4);
    u32 t5 = script_vm_func_002b8b78(0xddu, t2, t4, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e4094, 44)
extern "C" u32 ui_func_002e4094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = ui_func_0027dca0(t1, t0, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x2u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f127c, 44)
extern "C" u32 ui_func_002f127c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = (t0 + (t1 << 0x2u));
    u32 t3 = (t2 + 0x2000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x2a8u)));
    u32 t5 = battle_func_0028df54(t4, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f284c, 44)
extern "C" u32 func_002f284c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_002b4854(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_002b4854(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x6fu)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x6fu)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x002f6cc4, 44)
extern "C" u32 ui_func_002f6cc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x4a0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = ((t3 & 0x2u) == 0u) ? (0x1u) : (t3);
    u32 t5 = ((t3 & 0x2u) != 0u) ? (0x0u) : (t4);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fe8f8, 44)
extern "C" u32 engine_func_002fe8f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = engine_func_002df524(t1, t0, 0u, 0u);
    u32 t3 = engine_func_002e84f0(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030adbc, 44)
extern "C" u32 engine_func_0030adbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x1b4u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x1b4u)));
    u32 t4 = (t3 + t0);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(t4);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b5f8, 44)
extern "C" u32 ui_func_0030b5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = ui_func_0027dca0(t1, t0, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s8*>((t2 + 0xd4u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030bf0c, 44)
extern "C" u32 engine_func_0030bf0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = engine_func_002b47cc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = engine_func_002b47cc(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x98u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x98u)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x0031339c, 44)
extern "C" u32 func_0031339c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_002ae4c4(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_002ae4c4(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x54u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x54u)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x003186d4, 44)
extern "C" u32 battle_func_003186d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x16u)));
    u32 t4 = (t3 << 0x19u);
    u32 t5 = (t4 >> 0x1fu);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00318700, 44)
extern "C" u32 battle_func_00318700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x16u)));
    u32 t4 = (t3 << 0x1au);
    u32 t5 = (t4 >> 0x1fu);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00318998, 44)
extern "C" u32 battle_func_00318998(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x16u)));
    u32 t4 = (t3 << 0x18u);
    u32 t5 = (t4 >> 0x1fu);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031cccc, 44)
extern "C" u32 battle_func_0031cccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x16u)));
    u32 t4 = (t3 << 0x17u);
    u32 t5 = (t4 >> 0x1fu);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031f548, 44)
extern "C" u32 battle_func_0031f548(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0xa5u)));
    u32 t4 = (t3 << 0x1eu);
    u32 t5 = (t4 >> 0x1fu);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x003341f4, 44)
extern "C" u32 __h18_lift_003341f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003341f4");
extern "C" u32 __h18_lift_003341f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd16s((r0 + 0x1cu));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00334218; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (N != V) { r4 = 0x1u; }
    r1 = r4;
L_00334218:;
    _cfg_wr16((r0 + 0x2au), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00334220, 44)
extern "C" u32 __h18_lift_00334220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00334220");
extern "C" u32 __h18_lift_00334220(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd16s((r0 + 0x1eu));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00334244; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (N != V) { r4 = 0x1u; }
    r1 = r4;
L_00334244:;
    _cfg_wr16((r0 + 0x2cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00341c48, 44)
extern "C" u32 script_vm_func_00341c48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x28u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = script_vm_func_00152af8(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x28u)));
    u32 t3 = script_vm_func_002a7aa0(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((a0 + 0x28u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00348d58, 44)
extern "C" u32 engine_func_00348d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x202u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x200u)));
    u32 t4 = (t2 | 0x1u);
    u32 t5 = (t3 | 0x80u);
    *reinterpret_cast<u8*>((t1 + 0x202u)) = static_cast<u8>(t4);
    *reinterpret_cast<u8*>((t1 + 0x200u)) = static_cast<u8>(t5);
    return t1;
}

// DECOMP_FUNC(0x0034ef48, 44)
extern "C" u32 nn_sdk_func_0034ef48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = nn_sdk_func_003f6188(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    *reinterpret_cast<u32*>((a0 + 0x58u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x5cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x6u)) = static_cast<u8>(0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00353800, 44)
extern "C" u32 __h18_lift_00353800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00353800");
extern "C" u32 __h18_lift_00353800(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0023a24c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353824; }
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_00353824:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003577b0, 44)
extern "C" u32 __h18_lift_003577b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003577b0");
extern "C" u32 __h18_lift_003577b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a3438(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r4 = (r4 + 0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003577d4; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_003577d4:;
    r0 = (r4) - (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00357938, 44)
extern "C" u32 __h18_lift_00357938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357938");
extern "C" u32 __h18_lift_00357938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035795c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_0035795c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e7cc, 44)
extern "C" u32 func_0037e7cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0xdu)));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002bd630(t0, a1, a2, a3);
    u32 t2 = (a0 + 0x50u);
    u32 t3 = func_002b7770(t1, t2, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003834e0, 44)
extern "C" u32 __h18_lift_003834e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003834e0");
extern "C" u32 __h18_lift_003834e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x5c4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00383508; }
    r0 = 0x4u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00383508:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038b638, 44)
extern "C" u32 __h18_lift_0038b638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038b638");
extern "C" u32 __h18_lift_0038b638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, lr);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0015e7c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038b65c; }
    r0 = (sp) + (0x4u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002b4a0c(r0, r1, r2, r3);
    r0 = 0x1u;
L_0038b65c:;
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003959fc, 44)
extern "C" u32 engine_func_003959fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x24u);
    u32 t2 = engine_func_002c0bcc(0x12cu, a1, a2, a3);
    u32 t3 = (t2 + 0x96u);
    *reinterpret_cast<u32*>((t1 + 0x34u)) = static_cast<u32>(t3);
    *reinterpret_cast<u32*>((a0 + 0x1cu)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0039729c, 44)
extern "C" u32 __h18_lift_0039729c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039729c");
extern "C" u32 __h18_lift_0039729c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    r0 = __h18_call_003972c8(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    { u32 _a = (r4 + 0x1cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((r4 + 0x18u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a6598, 44)
extern "C" u32 shop_func_003a6598(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = shop_func_002ae650(a0, a1, a2, a3);
    u32 t1 = (t0 != 0xau) ? (0x0u) : (t0);
    if (t0 != 0xau) return t1;
    u32 t2 = camp_func_0022e58c(a0, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x2au)))) : (t2);
    return t3;
}

// DECOMP_FUNC(0x003c85dc, 44)
extern "C" u32 script_vm_func_003c85dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6e78(a0, a1, a2, a3);
    if (t0 == 0x2u) {
        u32 t1 = battle_func_002b6e60(t0, 0u, 0u, 0u);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x46u)));
        u32 t3 = camp_func_0022a0c4(t2, 0u, 0u, 0u);
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x6u)));
    }
    return 0x0u;
}

// DECOMP_FUNC(0x003c87f0, 44)
extern "C" u32 script_vm_func_003c87f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6e78(a0, a1, a2, a3);
    if (t0 == 0x2u) {
        u32 t1 = battle_func_002b6e60(t0, 0u, 0u, 0u);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x46u)));
        u32 t3 = camp_func_0022a0c4(t2, 0u, 0u, 0u);
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x8u)));
    }
    return 0x0u;
}

// DECOMP_FUNC(0x003db5a4, 44)
extern "C" u32 engine_func_003db5a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_003dad58(a0, a1, a2, a3);
    u32 t1 = engine_func_003da814(a0, 0u, 0u, 0u);
    u32 t2 = engine_func_003dba08(a0, 0u, 0u, 0u);
    u32 t3 = engine_func_003dc8b8(a0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x003e6140, 44)
extern "C" u32 __h18_lift_003e6140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6140");
extern "C" u32 __h18_lift_003e6140(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6160; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003e6160:;
    /* nop/hint */
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e84c4, 44)
extern "C" u32 __h18_lift_003e84c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e84c4");
extern "C" u32 __h18_lift_003e84c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e84ec; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
L_003e84ec:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8554, 44)
extern "C" u32 __h18_lift_003e8554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8554");
extern "C" u32 __h18_lift_003e8554(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e857c; }
    r0 = _cfg_rd32(sp);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
L_003e857c:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8598, 44)
extern "C" u32 __h18_lift_003e8598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8598");
extern "C" u32 __h18_lift_003e8598(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e85c0; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 8u)) >= 32u ? 0u : ((r0) << (((r0 << 8u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
L_003e85c0:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9180, 44)
extern "C" u32 __h18_lift_003f9180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9180");
extern "C" u32 __h18_lift_003f9180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_003f8c24(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = (r0 >> 12u);
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0010f480, 48)
extern "C" u32 __h18_lift_0010f480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f480");
extern "C" u32 __h18_lift_0010f480(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    r1 = _cfg_rd8((r0 + (r4 >> 3u)));
    r3 = (r4) & (0x7u);
    r2 = 0x1u;
    r0 = ((r3) >= 32u ? 0u : ((r2) << ((r3) & 31u)));
    r0 = (r0) & (0xffu);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121b50, 48)
extern "C" u32 engine_func_00121b50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = engine_func_002c3aa8(t0, a1, a2, a3);
    u32 t2 = (a0 + 0x10u);
    u32 t3 = engine_func_00131308(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_002c3a24(t0, 0u, 0u, 0u);
    return t3;
}

// DECOMP_FUNC(0x00122094, 48)
extern "C" u32 engine_func_00122094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[32] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = sp_base;
    u32 t1 = engine_func_001419bc(a1, t0, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((sp_base + 0x10u)))) : (0x0u);
    u32 t3 = (t2 + (t2 << 0x2u));
    u32 t4 = (t3 << 0xdu);
    return t4;
}

// DECOMP_FUNC(0x00138b38, 48)
extern "C" u32 __h18_lift_00138b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138b38");
extern "C" u32 __h18_lift_00138b38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138b64; }
L_00138b4c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r5;
    r0 = __h18_call_001455ec(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00138b4c; }
L_00138b64:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d2e4, 48)
extern "C" u32 engine_func_0014d2e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_00151d94(t1, a1, a2, a3);
    if (t2 == 0x0u) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    *reinterpret_cast<u32*>(a2) = static_cast<u32>(t3);
    return 0x1u;
}

// DECOMP_FUNC(0x0019da14, 48)
extern "C" u32 __h18_lift_0019da14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0019da14");
extern "C" u32 __h18_lift_0019da14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_0028c920(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a0f1c, 48)
extern "C" u32 engine_func_001a0f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = Npc2d_func_002fdfb8(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_00289628(t1, 0u, 0u, 0u);
    u32 t3 = engine_func_0028949c(t1, 0u, 0u, 0u);
    u32 t4 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001c33f0, 48)
extern "C" u32 battle_func_001c33f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x001dc618, 48)
extern "C" u32 __h18_lift_001dc618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dc618");
extern "C" u32 __h18_lift_001dc618(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = 0x25u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r4 = 0x0u;
L_001dc62c:;
    r1 = r4;
    r0 = 0x25u;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001dc62c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd008, 48)
extern "C" u32 __h18_lift_001dd008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dd008");
extern "C" u32 __h18_lift_001dd008(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    r0 = r4;
    r0 = __h18_call_00262bcc(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e4c4c, 48)
extern "C" u32 ui_func_001e4c4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = (t1 + 0xea0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = (t3 + 0x1u);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(t4);
    u32 t5 = (static_cast<s32>(t4) >= static_cast<s32>(0x1eu)) ? ((t4 - 0x1eu)) : (t4);
    if (static_cast<s32>(t4) >= static_cast<s32>(0x1eu)) { *reinterpret_cast<u32*>(t2) = static_cast<u32>(t5); }
    return 0x0u;
}

// DECOMP_FUNC(0x00219510, 48)
extern "C" u32 func_00219510(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_002b4854(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_002b4854(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x6fu)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x6fu)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x00219540, 48)
extern "C" u32 func_00219540(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_002b4854(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_002b4854(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x6fu)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x6fu)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x0022fc98, 48)
extern "C" u32 shop_func_0022fc98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x6u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002b902c(0x7u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0022fcc8, 48)
extern "C" u32 shop_func_0022fcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x5u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002b902c(0x8u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0024c48c, 48)
extern "C" u32 ui_func_0024c48c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x4u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002bffbc(0xau, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x00256750, 48)
extern "C" u32 shop_func_00256750(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x3u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002bffbc(0x9u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0025ce3c, 48)
extern "C" u32 __h18_lift_0025ce3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025ce3c");
extern "C" u32 __h18_lift_0025ce3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ce64; }
    r0 = r4;
    r0 = __h18_call_0028d5c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0025ce68; }
L_0025ce64:;
    r0 = 0x0u;
L_0025ce68:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00263784, 48)
extern "C" u32 __h18_lift_00263784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00263784");
extern "C" u32 __h18_lift_00263784(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
    r0 = (r0) + (0x8u);
    r1 = _cfg_rd8((r0 + (r4 >> 3u)));
    r3 = (r4) & (0x7u);
    r2 = 0x1u;
    r0 = ((r3) >= 32u ? 0u : ((r2) << ((r3) & 31u)));
    r0 = (r0) & (0xffu);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00269614, 48)
extern "C" u32 __h18_lift_00269614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269614");
extern "C" u32 __h18_lift_00269614(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r3);
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = r4;
    r0 = __h18_call_00346db0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
