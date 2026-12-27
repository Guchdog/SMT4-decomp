#include "ui/battle_hud.h"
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


extern "C" u32 __h18_call_00225e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225e4c"); // 0x00225e4c
extern "C" u32 __h18_call_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023de14"); // 0x0023de14
extern "C" u32 __h18_call_0024504c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024504c"); // 0x0024504c
extern "C" u32 __h18_call_0025cdf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025cdf8"); // 0x0025cdf8
extern "C" u32 __h18_call_0025ce3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025ce3c"); // 0x0025ce3c
extern "C" u32 __h18_call_0025ce6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025ce6c"); // 0x0025ce6c
extern "C" u32 __h18_call_0025ce8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025ce8c"); // 0x0025ce8c
extern "C" u32 __h18_call_0025cec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025cec4"); // 0x0025cec4
extern "C" u32 __h18_call_0028d27c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d27c"); // 0x0028d27c
extern "C" u32 __h18_call_0028d4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d4f0"); // 0x0028d4f0
extern "C" u32 __h18_call_0028d58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d58c"); // 0x0028d58c
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a4e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a4e50"); // 0x002a4e50
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74"); // 0x002b6f74
extern "C" u32 __h18_call_002b70f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b70f0"); // 0x002b70f0
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be548"); // 0x002be548
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00


extern "C" {
void engine_func_002c3b00(void* ptr);
void engine_func_00225e4c(void* ptr, u32 a1, u32 a2);
}

namespace smt4::ui {

// DECOMP_FUNC(0x003efa10, 56)
void Ui_NkmBaseTableLoad(BattleTableWork*, void*) {
    void* global_ptr = reinterpret_cast<void*>(0x004E629C);
    *reinterpret_cast<u32*>(global_ptr) = 0;
    engine_func_002c3b00(global_ptr);
    engine_func_00225e4c(global_ptr, 0x003576B8, 0x00100000);
}

// Independently bounded by the next code entry at 0x003efaa4; the literal
// pool at 0x003efa98..0x003efaa0 supplies the table values and destination.
// DECOMP_FUNC(0x003efa48, 92)
void func_003efa48() {
    struct TableEntry {
        u32 a;
        u32 b;
    };
    TableEntry* table = reinterpret_cast<TableEntry*>(0x00465788);
    u32 val = 0x00008202;
    const u32 const_b = 0x00040030;

    table[0] = { val, const_b };
    val += 0x0D00;
    table[1] = { val, const_b };
    val += 0x0900;
    table[2] = { val, const_b };
    val += 0x0900;
    table[3] = { val, const_b };
    val += 0x0800;
    table[4] = { val, const_b };
    val += 0x0800;
    table[5] = { val, const_b };
}

// These next independent reset entries are split by the preceding return and
// the PC-relative literal pools that feed their global-address loads.
// DECOMP_FUNC(0x003efaa4, 20)
void func_003efaa4() {
    *reinterpret_cast<u32*>(0x00473850) = 0;
}

// DECOMP_FUNC(0x003efab8, 20)
void func_003efab8() {
    *reinterpret_cast<u32*>(0x00472A50) = 0;
}

// DECOMP_FUNC(0x003efacc, 64)
void func_003efacc() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E588);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E590);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x004C7024) = 0xE7E3FFFF;
}

// DECOMP_FUNC(0x003efb0c, 44)
void func_003efb0c() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E5B0);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E5B8);
    p2[0] = 0;
    p2[1] = 0;
}

// The entry at 0x003f0040 is referenced by the literal at 0x00148380 in the
// already-matched func_00148350 callback installer; its shared pool is retained.
// DECOMP_FUNC(0x003f0040, 28)
void func_003f0040() {
    u32* p = reinterpret_cast<u32*>(0x00465270);
    p[0] = 0;
    p[1] = 0;
}

// DECOMP_FUNC(0x0025d3fc, 7328)
extern "C" u32 __h18_lift_0025d3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_BattleCommandMenu");
extern "C" u32 __h18_lift_0025d3fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x9cu);
    r11 = r0;
    r0 = (r0) + (0x3000u);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025d42c; }
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025f088; }
L_0025d42c:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xc2u; }
    if (Z) { _cfg_wr32((sp + 0x20u), r0); }
    if (Z) { goto L_0025d454; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xbbu; }
    if (!Z) { r0 = 0xb3u; }
    _cfg_wr32((sp + 0x20u), r0);
L_0025d454:;
    r0 = (r11) + (0x3400u);
    r0 = (r0) + (0xcu);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x29u, N, Z, C, V); }
    if (!Z) { goto L_0025d4cc; }
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd8((r0 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025f088; }
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x44u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0025d4cc; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
L_0025d4cc:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd8((r0 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025f088; }
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x48u));
    _cfg_wr32((sp + 0x90u), r1);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V); }
    if (!Z) { goto L_0025d540; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0025d540; }
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r11) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x1ccu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { _cfg_wr32((sp + 0x90u), r0); }
L_0025d540:;
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x48u));
    _cfg_wr32((sp + 0x8cu), r1);
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V); }
    if (Z) { goto L_0025d568; }
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V); }
    if (!Z) { goto L_0025d570; }
L_0025d568:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x8cu), r0);
L_0025d570:;
    r1 = 0x0u;
    r0 = r11;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x84u), r0);
    r0 = (r11) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd32((sp + 0x7cu));
    s[17] = 0x3f800000u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x24u));
    s[18] = 0x0u;
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = 0x3f333333u; }
    if (Z || (N != V)) { goto L_0025e170; }
L_0025d5d8:;
    r0 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025d5fc; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025e160; }
L_0025d5fc:;
    r0 = ((r9 << 3u)) - (r9);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r11) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x258u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = (r0) + (r9);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r4 = 0x3du;
    r2 = 0x72u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x73u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x74u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025d6cc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0025dbb0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0025ddb0; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0025dfd8; }
    goto L_0025e158;
L_0025d6cc:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x76u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x75u;
    r1 = (r0) + (r7);
    r0 = 0x3eu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x77u;
    r1 = (r0) + (r7);
    r0 = 0x48u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025d7e0; }
    r10 = 0x0u;
    r8 = 0x1u;
    _cfg_wr32((sp + 0x94u), r10);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r1 = _cfg_rd32((r1 + 0x5cu));
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32(sp, r1);
    r4 = _cfg_add_f(r0, r9, N, Z, C, V);
    if (Z) { goto L_0025d970; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0025d9e0; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25d7c4u) + (0xc0u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    goto L_0025da20;
L_0025d7e0:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r10 = 0x1u;
    r8 = r10;
    r4 = _cfg_add_f(r0, r9, N, Z, C, V);
    _cfg_wr32((sp + 0x94u), r10);
    if (Z) { goto L_0025d804; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025d834; }
    goto L_0025d898;
L_0025d804:;
    r2 = (0x25d80cu) + (0x7cu);
    r1 = (0x25d810u) + (0x74u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x1u;
    r10 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = __h18_call_0025cec4(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r8 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025d944;
L_0025d834:;
    /* nop/hint */
    r0 = __h18_call_0025ce8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025d898; }
    r2 = (0x25d850u) + (0x40u);
    r1 = (0x25d854u) + (0x30u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x1u;
    r10 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = __h18_call_0025ce6c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r8 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025d944;
L_0025d898:;
    r10 = (r4) - (0x2u);
    r0 = __h18_call_0025ce8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r10 = (r4) - (0x1u); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x44a8u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_0025d8f4; }
    r0 = (r10) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25d8d8u) - (0x54u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    goto L_0025d934;
L_0025d8f4:;
    r1 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd32((r1 + 0x5cu));
    r1 = (r11) + ((r1 << 4u));
    r0 = (r1) + ((r10 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16s((r0 + 0x1cu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25d920u) - (0x9cu);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r10 = r0;
L_0025d934:;
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = (~(0x0u));
    r0 = __h18_call_0025ce3c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
L_0025d944:;
    r0 = 0x525u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025da48; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x80u), r0); }
    if (Z) { goto L_0025da44; }
    goto L_0025da48;
L_0025d970:;
    r0 = _cfg_rd16((r1 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025d9a0; }
    r2 = (0x25d98cu) - (0x104u);
    r1 = (0x25d990u) - (0x10cu);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025d9b0;
L_0025d9a0:;
    r2 = (0x25d9a8u) - (0x118u);
    r1 = (0x25d9acu) - (0x128u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_0025d9b0:;
    r0 = _cfg_rd32(sp);
    r1 = 0x1u;
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x80u), r1);
    if (Z) { goto L_0025da48; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0024504c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r8 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025da48;
L_0025d9e0:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    r0 = (r11) + ((r0 << 4u));
    r0 = (r0) + ((r4 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16s((r0 + 0x1au));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25da0cu) - (0x188u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r10 = r0;
L_0025da20:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    r0 = (r11) + ((r0 << 1u));
    r0 = (r0) + (0x3800u);
    r0 = _cfg_rd16s((r0 + 0xf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0025da48; }
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0025ce3c(r0, r1, r2, r3);
L_0025da44:;
    _cfg_wr32((sp + 0x80u), r0);
L_0025da48:;
    r1 = 0x8cu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025daa4; }
    r1 = _cfg_rd32((sp + 0x94u));
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x49u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025dad0;
L_0025daa4:;
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x49u;
    r0 = __h18_call_002b70f0(r0, r1, r2, r3);
L_0025dad0:;
    r1 = 0x8bu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r1 = (r1) + (r7);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_0025db40; }
    s[3] = s[18];
    s[2] = s[19];
    r1 = 0xffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025db54;
L_0025db40:;
    s[3] = s[18];
    s[2] = s[19];
    r1 = 0x787878ffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025db54:;
    r1 = 0x86u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = 0x4u;
    r4 = (sp) + (0x4u);
    r3 = (0x25db70u) + (0x368u);
    r1 = 0x49u;
    _cfg_wr32(sp, r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e158;
L_0025dbb0:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x76u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x3eu;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r7);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x75u;
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x48u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r7);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x77u;
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0025dc70; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = (r0) + (r9);
    r0 = r2;
    r0 = __h18_call_0028d58c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025dc8c;
L_0025dc70:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d4f0(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x10u), r0);
L_0025dc8c:;
    r8 = r0;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x80u), r0);
    r1 = 0x8cu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = 0x0u;
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x49u;
    r0 = r8;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25dcf4u) + (0x1e8u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x8bu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r7);
    r0 = (r0) + (r3);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[16];
    s[3] = s[18];
    s[2] = s[19];
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = 0xffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x86u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = r0;
    r1 = 0x4u;
    r8 = (sp) + (0x4u);
    r2 = (0x25dd70u) + (0x168u);
    r0 = 0x49u;
    _cfg_wr32(sp, r1);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r3 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r3 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = (r0) + (r7);
    r1 = (r1) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e158;
L_0025ddb0:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x76u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x75u;
    r1 = (r0) + (r7);
    r0 = 0x3eu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = 0x0u;
    r0 = (r0) + (r9);
    r0 = (r11) + ((r0 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16s((r0 + 0x80u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25de2cu) + (0xb0u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0028d27c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x80u), r0); }
    r1 = 0x8bu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r1 = (r1) + (r7);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_0025dee0; }
    s[3] = s[18];
    s[2] = s[19];
    r1 = 0xffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025def4;
L_0025dee0:;
    s[3] = s[18];
    s[2] = s[19];
    r1 = 0x787878ffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025def4:;
    r1 = 0x8cu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x49u;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r1 = 0x8au;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (0x25df48u) + (0x3d0u);
    r2 = 0x74u;
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = 0x8au;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = 0x4u;
    r8 = (sp) + (0x4u);
    r3 = (0x25df98u) - (0xc0u);
    r1 = 0x49u;
    _cfg_wr32(sp, r2);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e158;
L_0025dfd8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_0025e028; }
    r0 = 0x1u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = (r0) + (r9);
    r0 = (r0) & (0xffu);
    r0 = __h18_call_0025cdf8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25e018u) - (0x13cu);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e090;
L_0025e028:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r8 = 0x0u;
    r4 = r8;
    r10 = (r0) + (r9);
L_0025e038:;
    r0 = (r4) + (0x2eu);
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025e084; }
    (void)_cfg_sub_f(r10, r8, N, Z, C, V);
    if (!Z) { r8 = (r8) + (0x1u); }
    if (!Z) { goto L_0025e084; }
    r0 = 0x1u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (r4) & (0xffu);
    r0 = __h18_call_0025cdf8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25e074u) - (0x198u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e090;
L_0025e084:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0025e038; }
L_0025e090:;
    r1 = 0x8bu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r1 = (r1) + (r7);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_0025e100; }
    s[3] = s[18];
    s[2] = s[19];
    r1 = 0xffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e114;
L_0025e100:;
    s[3] = s[18];
    s[2] = s[19];
    r1 = 0x787878ffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025e114:;
    r1 = 0x8cu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x49u;
    r0 = (~(0x2u));
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
L_0025e158:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_0025e160:;
    r0 = _cfg_rd32((sp + 0x24u));
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (N != V) { goto L_0025d5d8; }
L_0025e170:;
    r0 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025f088; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x28u));
    r8 = (r4) + (r1);
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0xd5u; }
    if (Z) { goto L_0025e1c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0xcfu; }
    if (!Z) { r4 = 0xc9u; }
L_0025e1c0:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (r4);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r11) + (0x400u);
    r0 = (r0) + (0x224u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0x3du;
    r2 = 0x96u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x97u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x98u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x5bu;
    r2 = 0x99u;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025e450; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r11) + ((r0 << 1u));
    r0 = (r0) + (0x5700u);
    r0 = _cfg_rd16s((r0 + 0x2cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025e450; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0025e450; }
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x65u;
    r2 = 0x9au;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0025e300:;
    r1 = 0x9au;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x44ea00u;
    goto L_0025e320;
L_0025e320:;
    r1 = _cfg_rd32(r0);
    r0 = 0x3u;
    r9 = (r1) + (0x1000u);
    r9 = (r9) + (0x30cu);
    r1 = _cfg_rd32(r9);
    r1 = (r9) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0025e360; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_0025e360:;
    r10 = 0x1u;
    _cfg_wr32(sp, r10);
    r2 = _cfg_rd32((r5 + 0xcu));
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r5 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) + (r1);
    r3 = _cfg_rd16s((r2 + 0x2u));
    r1 = (r12) + (r5);
    r12 = (r0) + (r7);
    r0 = (r1) + (r6);
    r2 = _cfg_rd16s(r2);
    r1 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r11) + (0x6b0u);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r7);
    r5 = (r0) + (r1);
    r0 = (r11) + (0x6b0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) + (r6);
    r9 = 0x6fu;
    r3 = (r0) + (r1);
    r2 = 0x9cu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0025e424; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_0025e424:;
    r0 = _cfg_rd32((sp + 0x84u));
    s[16] = 0x3f0ccccdu;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025e484; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0025e950; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0025eb50; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0025edac; }
    goto L_0025efcc;
L_0025e450:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x65u;
    r2 = 0x9bu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e300;
L_0025e484:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9eu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025e558; }
    r10 = 0x0u;
    r5 = 0x1u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r1 = _cfg_rd32((r1 + 0x5cu));
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r9 = r0;
    if (Z) { goto L_0025e6a0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0025e724; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25e53cu) + (0x1d4u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    goto L_0025e764;
L_0025e558:;
    r10 = 0x1u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r5 = r10;
    if (Z) { goto L_0025e574; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025e5a4; }
    goto L_0025e5e8;
L_0025e574:;
    r2 = (0x25e57cu) + (0x198u);
    r1 = (0x25e580u) + (0x190u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x1u;
    r8 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = __h18_call_0025cec4(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r5 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025e78c;
L_0025e5a4:;
    /* nop/hint */
    r0 = __h18_call_0025ce8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025e5e8; }
    r2 = (0x25e5c0u) + (0x15cu);
    r1 = (0x25e5c4u) + (0x14cu);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x1u;
    r8 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = __h18_call_0025ce6c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r5 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025e78c;
L_0025e5e8:;
    r9 = (r8) - (0x2u);
    r0 = __h18_call_0025ce8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = (r8) - (0x1u); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0025e648; }
    r0 = (r9) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25e62cu) + (0xe4u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    goto L_0025e688;
L_0025e648:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    r0 = (r11) + ((r0 << 4u));
    r0 = (r0) + ((r9 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16s((r0 + 0x1cu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25e674u) + (0x9cu);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r8 = r0;
L_0025e688:;
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = (~(0x0u));
    r0 = __h18_call_0025ce3c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    /* nop/hint */
    goto L_0025e78c;
L_0025e6a0:;
    r0 = _cfg_rd16((r9 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025e6d0; }
    r2 = (0x25e6bcu) + (0x58u);
    r1 = (0x25e6c0u) + (0x50u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e6e0;
L_0025e6d0:;
    r2 = (0x25e6d8u) + (0x44u);
    r1 = (0x25e6dcu) + (0x34u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_0025e6e0:;
    r0 = 0x1u;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    if (Z) { goto L_0025e78c; }
    r0 = _cfg_rd16((r9 + 0x46u));
    r0 = __h18_call_0024504c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r5 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_0025e78c;
L_0025e724:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    r0 = (r11) + ((r0 << 4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = (r0) + (0x3400u);
    r0 = _cfg_rd16s((r0 + 0x1au));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25e750u) - (0x40u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r8 = r0;
L_0025e764:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    r0 = (r11) + ((r0 << 1u));
    r0 = (r0) + (0x3800u);
    r0 = _cfg_rd16s((r0 + 0xf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0025e78c; }
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0025ce3c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
L_0025e78c:;
    r1 = 0xa9u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025e7e8; }
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r10);
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r3);
    r3 = 0x74u;
    r0 = (r0) + (r2);
    r2 = (r1) + (r7);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e814;
L_0025e7e8:;
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x74u;
    r0 = __h18_call_002b70f0(r0, r1, r2, r3);
L_0025e814:;
    r1 = 0xa8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025e884; }
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r0 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r1) + (r3);
    r1 = (r0) + (r7);
    r2 = (r2) + (r12);
    r0 = (r2) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r1 = 0x72e027ffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x30u);
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e8fc;
L_0025e884:;
    r1 = _cfg_rd32((sp + 0x80u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0xau));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0xau));
    s[4] = s[17];
    r1 = (r1) + (r12);
    r0 = (r2) + (r3);
    r0 = (r0) + (r7);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_0025e8e8; }
    s[3] = s[18];
    s[2] = s[16];
    r1 = (~(0x0u));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e8fc;
L_0025e8e8:;
    s[3] = s[18];
    s[2] = s[16];
    r1 = 0x787878ffu;
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025e8fc:;
    r1 = 0xa3u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (0x25e910u) + (0x324u);
    r2 = 0x74u;
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = (r0) + (r2);
    r2 = (r1) + (r7);
    r1 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025efcc;
L_0025e950:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9eu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0025e9d4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r8;
    /* nop/hint */
    r0 = __h18_call_0028d58c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025e9e8;
L_0025e9d4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d4f0(r0, r1, r2, r3);
L_0025e9e8:;
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r5;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25ea00u) - (0x2f0u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0xa8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ea6c; }
    r2 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r0 = (r2) + (r3);
    s[4] = s[17];
    r2 = (r1) + (r12);
    r1 = (r0) + (r7);
    r0 = (r2) + (r6);
    s[0] = r1;
    s[2] = r0;
    s[3] = s[18];
    r1 = 0x72e027ffu;
    r2 = (sp) + (0x30u);
    r0 = 0x3u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    goto L_0025eab8;
L_0025ea6c:;
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r0 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r1) + (r3);
    r0 = (r0) + (r7);
    r1 = (r2) + (r12);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = (~(0x0u));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025eab8:;
    r1 = 0xa9u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = 0x0u;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r3 = 0x74u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0xa3u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x4u;
    r3 = (0x25eb14u) + (0x120u);
    r2 = 0x74u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r8);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025efcc;
L_0025eb50:;
    r0 = (r11) + ((r8 << 1u));
    r0 = (r0) + (0x3400u);
    r5 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x80u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_0028d27c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x10u));
    if (Z) { r5 = 0x1u; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25eb88u) + (0xb0u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0xa8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ec3c; }
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r0 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r1) + (r3);
    r0 = (r0) + (r7);
    r1 = (r2) + (r12);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r1 = 0x72e027ffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x30u);
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025ecc8;
L_0025ec3c:;
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r0 = (r1) + (r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r2) + (r12);
    r0 = (r0) + (r7);
    r1 = (r1) + (r6);
    if (Z) { goto L_0025ec9c; }
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = (~(0x0u));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025ecc8;
L_0025ec9c:;
    s[0] = r0;
    s[2] = r1;
    s[4] = s[17];
    s[3] = s[18];
    r1 = 0x787878ffu;
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025ecc8:;
    r1 = 0xa9u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x74u;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r1 = 0xa7u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = 0x74u;
    r1 = (0x25ed20u) + (0x374u);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = 0xa7u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r2 = (0x25ed6cu) - (0x138u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r3);
    r2 = (r2) + (r7);
    r0 = (r0) + (r1);
    r1 = (r0) + (r6);
    r3 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025efcc;
L_0025edac:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { r9 = 0x0u; }
    if (Z) { r5 = r9; }
    if (Z) { goto L_0025ee24; }
    r0 = 0x1u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (r8) & (0xffu);
    r0 = __h18_call_0025cdf8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25ee14u) - (0x1dcu);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025ee7c;
L_0025ee24:;
    r0 = (r5) + (0x2eu);
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025ee70; }
    (void)_cfg_sub_f(r9, r8, N, Z, C, V);
    if (!Z) { r9 = (r9) + (0x1u); }
    if (!Z) { goto L_0025ee70; }
    r0 = 0x1u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (r5) & (0xffu);
    r0 = __h18_call_0025cdf8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x25ee60u) - (0x228u);
    r0 = (sp) + (0x30u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025ee7c;
L_0025ee70:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0025ee24; }
L_0025ee7c:;
    r1 = 0xa8u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025eeec; }
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r0 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r1) + (r3);
    r0 = (r0) + (r7);
    r1 = (r2) + (r12);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r1 = 0x72e027ffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x30u);
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025ef88;
L_0025eeec:;
    r1 = _cfg_rd32((sp + 0x80u));
    r3 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r4 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r0 = (r1) + (r3);
    if (Z) { goto L_0025ef50; }
    r1 = (r2) + (r12);
    r0 = (r0) + (r7);
    r1 = (r1) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r2 = (sp) + (0x30u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = (~(0x0u));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0025ef88;
L_0025ef50:;
    r1 = (r0) + (r7);
    r2 = (r2) + (r12);
    r0 = (r2) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[17];
    s[3] = s[18];
    s[2] = s[16];
    r1 = 0x787878ffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x30u);
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_0025ef88:;
    r1 = 0xa9u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r6);
    r3 = 0x74u;
    r0 = (~(0x2u));
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
L_0025efcc:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0025f088; }
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0xc8u; }
    if (Z) { goto L_0025f004; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0xc1u; }
    if (!Z) { r1 = 0xb9u; }
L_0025f004:;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = (r11) + (0x5700u);
    r8 = (sp) + (0x20u);
    r3 = _cfg_rd16s((r1 + 0x2au));
    r2 = _cfg_rd16s((r1 + 0x28u));
    r12 = 0x0u;
    r4 = 0x65u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = 0x7du;
    r8 = 0x80u;
    r1 = _cfg_rd16s((r1 + 0x26u));
    r9 = 0x7fu;
    r10 = (sp) + (0x14u);
    r5 = 0x7eu;
    r2 = 0x7cu;
    _cfg_wr32((sp + 0x1cu), r1);
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32(sp, r9);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = (sp) + (0x8u);
    r12 = 0x7bu;
    r4 = 0x81u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x15u;
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r2 = (r2) + (r7);
    r1 = (r1) + (r6);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
L_0025f088:;
    sp = (sp) + (0x9cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// The original aggregate span contains 143 independently bounded code/pool
// records. The first entry below is the exported message-window routine; its
// remaining exact leaf records are in battle_hud_exact_batch.cpp.
// DECOMP_FUNC(0x003f34f8, 440)
extern "C" u32 __h18_lift_003f34f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_BattleMessageWindow");
extern "C" u32 __h18_lift_003f34f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x8u);
    r3 = 0x20u;
    r1 = 0x35619cu;
    r0 = 0x4d43e0u;
    r2 = 0x10u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r0 = 0x44e660u;
    r4 = 0x4d43d0u;
    r5 = 0x0u;
    _cfg_wr32(r0, r5);
    r0 = r4;
    _cfg_wr32(r4, r5);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x3576b8u;
    r0 = r4;
    r0 = r0;
    r4 = (r4) - (0xb4u);
    r2 = 0x4306c0u;
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r4 + 0x10u), r5);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    r1 = 0x10u;
    r3 = 0x100u;
    r12 = 0x4u;
    _cfg_wr32((r4 + 0x30u), r5);
    r0 = (r4) + (0x34u);
    r7 = (~(0x0u));
    r6 = 0x420b9cu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = r4;
    _cfg_wr32(r4, r6);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002a4e50(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x14dbd0u;
    r0 = r4;
    r0 = r0;
    r0 = (r4) + (0x3cu);
    r2 = 0x4307c0u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    r4 = r0;
    _cfg_wr32((r0 + 0x24u), r5);
    r1 = 0x8u;
    r3 = 0x100u;
    r12 = 0x4u;
    _cfg_wr32((r0 + 0x30u), r5);
    r0 = (r0 + 0x30u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = r4;
    _cfg_wr32(r4, r6);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002a4e50(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x14dbd0u;
    r0 = r4;
    r0 = r0;
    r4 = 0x4d4394u;
    r2 = 0x4308c0u;
    r1 = 0x8u;
    r3 = 0x80u;
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r4 + 0x10u), r5);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    r12 = 0x4u;
    _cfg_wr32((r4 + 0x30u), r5);
    r0 = (r4) + (0x34u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = r4;
    _cfg_wr32(r4, r6);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002a4e50(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = 0x100000u;
    r1 = 0x14dbd0u;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// This first routine is a tail-call wrapper; the remaining bounded records
// from the original aggregate span are in battle_hud_exact_batch.cpp.
// DECOMP_FUNC(0x003ec954, 148)
extern "C" u32 __h18_lift_003ec954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_BattleActionEffectOverlay");
extern "C" u32 __h18_lift_003ec954(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = 0x4e9ba8u;
    _cfg_wr32(r4, r5);
    r0 = r4;
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x3576b8u;
    r0 = r4;
    r0 = r0;
    r0 = 0x471b94u;
    r2 = 0x100000u;
    r1 = 0x357964u;
    _cfg_wr32(r0, r5);
    r0 = r0;
    r0 = 0x471b9cu;
    r1 = 0x1u;
    r2 = 0x100000u;
    _cfg_wr32(r0, r5);
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = 0x357938u;
    r0 = r0;
    r0 = 0x471b98u;
    r2 = 0x100000u;
    r1 = 0x360474u;
    _cfg_wr32(r0, r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

} // namespace smt4::ui
