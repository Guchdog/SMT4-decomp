#include "engine/map_field.h"
#include "engine/map_runtime.h"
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


extern "C" u32 __h18_call_00141080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141080"); // 0x00141080
extern "C" u32 __h18_call_002010e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002010e8"); // 0x002010e8
extern "C" u32 __h18_call_00234ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocTexCtrl_func_00234ca8"); // 0x00234ca8
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350"); // 0x002ac350
extern "C" u32 __h18_call_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384"); // 0x002ac384
extern "C" u32 __h18_call_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac3b8"); // 0x002ac3b8
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002b4a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4a50"); // 0x002b4a50
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_0038e4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038e4c4"); // 0x0038e4c4
extern "C" u32 __h18_call_00393838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocTexCtrl_func_00393838"); // 0x00393838
extern "C" u32 __h18_call_003941c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003941c0"); // 0x003941c0


extern "C" void* UiEngine_GetContext();

extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_00253eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253eb0"); // 0x00253eb0
extern "C" u32 __h18_call_00253de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253de0"); // 0x00253de0
extern "C" u32 __h18_call_00253ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253ba8"); // 0x00253ba8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_0025b6e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025b6e8"); // 0x0025b6e8
extern "C" u32 __h18_call_00253aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253aa0"); // 0x00253aa0
extern "C" u32 __h18_call_0028549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028549c"); // 0x0028549c
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_0025387c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025387c"); // 0x0025387c
extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4
extern "C" u32 __h18_call_0025382c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025382c"); // 0x0025382c
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_00253814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253814"); // 0x00253814
extern "C" u32 __h18_call_0025c064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c064"); // 0x0025c064
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_00253634(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253634"); // 0x00253634
extern "C" u32 __h18_call_0025c294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025c294"); // 0x0025c294
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_00256790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256790"); // 0x00256790
extern "C" u32 __h18_call_00287ce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287ce0"); // 0x00287ce0
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_0027f150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f150"); // 0x0027f150
extern "C" u32 __h18_call_002dfad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dfad4"); // 0x002dfad4
extern "C" u32 __h18_call_002df8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002df8d4"); // 0x002df8d4
extern "C" u32 __h18_call_00287c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287c44"); // 0x00287c44

namespace smt4::engine {

// DECOMP_FUNC(0x00208ce8, 16796)
// Incomplete source reconstruction retained; unverified.
#if 0
void Map_Field3DManager(MapFieldWork* work, void* scene_ctx) {
    // The callback arguments are not consumed by the ARM routine; its owner
    // is the global map-enemy workspace and its per-frame status is reached
    // through the engine-context getter.
    (void)work;
    (void)scene_ctx;

    // 0x00208CFC..0x00208D4C: clear bit 0x10 in the status byte of each of
    // the 16 context records (stride 0x14, byte offset 0xF20).  The listing
    // calls the context getter twice; preserve both calls and the first result
    // (used by the not-yet-recovered entry dispatcher).
    auto* dispatch_context = static_cast<u8*>(UiEngine_GetContext());
    auto* flags_context = static_cast<u8*>(UiEngine_GetContext());
    (void)dispatch_context;
    for (u32 index = 0; index < 16; ++index) {
        flags_context[index * 0x14u + 0xF20u] &= static_cast<u8>(~0x10u);
    }

    // 0x00208D58..0x00208D68: field_3040 is a one-frame countdown, clamped
    // at zero.  Its storage offset is established in MapEnemyWork by the
    // allocation/initialization listing in map_runtime.h.
    if (g_MapEnemyWork->field_3040 != 0) {
        --g_MapEnemyWork->field_3040;
    }

    // The remaining 32-entry state dispatch and its movement/collision,
    // encounter, and event branches are still under reconstruction.  Their
    // switch table spans states 0..0x19 at 0x00208D80..0x00208DF4.
}
#endif
// Exact ARM-state bytes from code.bin for the verified 16796-byte span.

// Lifted from 0x00208ce8 (16796 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x00208ce8, 16796)
extern "C" u32 __h18_lift_00208ce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Map_Field3DManager");
extern "C" u32 __h18_lift_00208ce8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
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
    r0 = 0x447600u;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0x84u);
    r7 = _cfg_rd32(r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r12 = r0;
    r0 = 0x0u;
    r1 = r0;
L_00208d14:;
    r2 = (r0) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    r3 = (r12) + ((r2 << 2u));
    r2 = (r0) + ((r0 << 2u));
    r4 = _cfg_rd8((r3 + 0xf20u));
    r2 = (r12) + ((r2 << 2u));
    r1 = (r1) + (0x2u);
    r4 = (r4) & ~(0x10u);
    _cfg_wr8((r3 + 0xf20u), r4);
    r3 = _cfg_rd8((r2 + 0xf20u));
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    r3 = (r3) & ~(0x10u);
    _cfg_wr8((r2 + 0xf20u), r3);
    if (N != V) { goto L_00208d14; }
    r9 = (r7) + (0x3000u);
    r11 = 0x447e88u;
    r0 = _cfg_rd32((r9 + 0x40u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r9 + 0x40u), r0); }
L_00208d6c:;
    r0 = (r6) + ((r6 << 1u));
    r4 = (r7) + ((r0 << 7u));
    { u32 _a = (r4 + 0x34u); u32 _wb = (r4 + 0x34u); r0 = _cfg_rd8(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ce10; }
    r0 = _cfg_rd32((r4 + 0x84u));
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00208df8; case 1u: goto L_00209320; case 2u: goto L_00209450; case 3u: goto L_002096a4; case 4u: goto L_00209788; case 5u: goto L_002099b8; case 6u: goto L_00209cd4; case 7u: goto L_0020a008; case 8u: goto L_0020a63c; case 9u: goto L_0020ab28; case 10u: goto L_0020abbc; case 11u: goto L_0020acac; case 12u: goto L_0020ad54; case 13u: goto L_0020b080; case 14u: goto L_0020b958; case 15u: goto L_0020bf40; case 16u: goto L_0020c1a8; case 17u: goto L_0020c274; case 18u: goto L_0020c2e0; case 19u: goto L_0020c450; case 20u: goto L_0020c56c; case 21u: goto L_0020c69c; case 22u: goto L_0020c808; case 23u: goto L_0020ce10; case 24u: goto L_0020ccc8; case 25u: goto L_0020c974; default: break; } }
    goto L_0020ce10;
L_00208df8:;
    r8 = (r4) + (0x100u);
    r0 = _cfg_rd16s((r8 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00208e34; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_002097c4; }
L_00208e34:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00208e54; }
    r0 = r4;
    r0 = __h18_call_00253de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002092b8; }
L_00208e54:;
    r1 = _cfg_rd32((r4 + 0x88u));
    r12 = _cfg_rd32((r4 + 0x16cu));
    r5 = (r4) + (0x20u);
    r2 = _cfg_rd32((r4 + 0x90u));
    r3 = (r1) + (0x1u);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r12) + (0x1u);
    _cfg_wr32((r4 + 0x16cu), r1);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x90u), r2);
    r1 = (sp) + (0xcu);
    _cfg_wr32((r4 + 0x88u), r3);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00209834; }
    r0 = 0x49f91cu;
    r5 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_00208ecc; }
    r0 = 0x17u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
L_00208ecc:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00208ef4; }
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r0, 0x168u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00208ef4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x7cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002092b8; }
L_00208ef4:;
    r3 = (sp) + (0xcu);
    r12 = _cfg_rd32(r11);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    r10 = (sp) + (0x1cu);
    s[2] = _cfg_rd32((r12 + 0x20u));
    s[1] = r1;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r12) + (0x1cu);
    s[0] = 0x420c0000u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[18] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    r0 = 0x270fu;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = r2;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r1 = _cfg_rd32((r4 + 0x8cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { s[16] = 0x44160000u; }
    if (N == V) { goto L_00208f6c; }
    r0 = _cfg_rd32((r4 + 0x174u));
    r1 = 0x448ca8u;
    r0 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0x2u));
    s[0] = r0;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
L_00208f6c:;
    r0 = _cfg_rd8((r4 + 0x7du));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r8 + 0x3du)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00209090; }
    r0 = _cfg_rd32((r9 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r4 + 0x7cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00209090; }
    r0 = _cfg_rd32((r9 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00209090; }
    r0 = 0x447600u;
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
L_00208fb4:;
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 7u));
    { u32 _a = (r0 + 0x34u); u32 _wb = (r0 + 0x34u); r3 = _cfg_rd8(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209018; }
    r3 = _cfg_rd32((r0 + 0x84u));
    r3 = (r3) - (0x7u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_00209000; case 1u: goto L_00209000; case 2u: goto L_00209018; case 3u: goto L_00209018; case 4u: goto L_00209018; case 5u: goto L_00209018; case 6u: goto L_00209000; case 7u: goto L_00209000; case 8u: goto L_00209000; default: break; } }
    goto L_00209018;
L_00209000:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209090; }
    r1 = _cfg_rd8((r0 + 0x13du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209028; }
    goto L_00209090;
L_00209018:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00208fb4; }
    goto L_00209090;
L_00209028:;
    r0 = (r0) + (0x20u);
    r12 = (r12) + (0x1cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r1 = (sp) + (0xcu);
    s[17] = s[0];
    r0 = (r0) + (0x1cu);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[0]));
    r1 = 0x43fa0000u;
    r0 = s[1];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0020908c; }
    r0 = (r1) - (0x640000u);
    r1 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00209090; }
    r1 = s[17];
    r0 = (r0) + (0x320000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00209090; }
L_0020908c:;
    r10 = 0x1u;
L_00209090:;
    r0 = _cfg_rd8((r4 + 0x7du));
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00209154; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002090b4; }
    r0 = _cfg_rd32((r9 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00209150; }
L_002090b4:;
    r0 = _cfg_rd8((r4 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209150; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V); }
    if (Z) { goto L_00209150; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_00209150; }
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V); }
    if (Z) { goto L_00209150; }
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V); }
    if (Z) { goto L_00209150; }
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V); }
    if (Z) { goto L_00209150; }
    r0 = _cfg_rd32(r11);
    r0 = _cfg_rd8((r0 + 0x180u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209154; }
    r1 = 0x88888889u;
    r2 = _cfg_rd32((r4 + 0x88u));
    r0 = 0x0u;
    r3 = r2;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r0)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r2))); r0 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_asr32(r3, 3u);
    r0 = (r0) - (_cfg_asr32(r3, 31u));
    r0 = (r0) - ((r0 << 4u));
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_00209150; }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x50u, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_00209154; }
L_00209150:;
    r8 = 0x1u;
L_00209154:;
    r0 = 0x49f91cu;
    r1 = (r8) | (r5);
    r0 = _cfg_rd32((r0 + 0x1c0u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_002091bc; }
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[18])));
    r1 = 0x42f00000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_002091bc; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002091bc; }
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209208; }
L_002091bc:;
    r1 = _cfg_rd32((r4 + 0x8cu));
    r0 = 0x270fu;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002092e4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x7cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_002092e4; }
    goto L_00209290;
L_00209208:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020c66c; }
    r0 = 0x447600u;
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
L_0020921c:;
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 7u));
    { u32 _a = (r0 + 0x34u); u32 _wb = (r0 + 0x34u); r3 = _cfg_rd8(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209280; }
    r3 = _cfg_rd32((r0 + 0x84u));
    r3 = (r3) - (0x7u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_00209268; case 1u: goto L_00209268; case 2u: goto L_00209280; case 3u: goto L_00209280; case 4u: goto L_00209280; case 5u: goto L_00209280; case 6u: goto L_00209268; case 7u: goto L_00209268; case 8u: goto L_00209268; default: break; } }
    goto L_00209280;
L_00209268:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r0 + 0x13cu), r1); }
L_00209274:;
    r0 = 0x5au;
    _cfg_wr32((r9 + 0x40u), r0);
    goto L_0020c66c;
L_00209280:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0020921c; }
    goto L_00209274;
L_00209290:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = 0x43480000u;
    s[1] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002092c8; }
L_002092b8:;
    r0 = 0x9u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_002092c8:;
    { u32 _a = (r4 + 0x88u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_002092e4; }
    r0 = 0x4u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_002092e4:;
    r0 = _cfg_rd32((r4 + 0x16cu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0020ce10; }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_00209cc8; }
L_00209308:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00209cc8;
L_00209320:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = (r4) + (0x20u);
    r5 = (sp) + (0xcu);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1u;
    s[0] = 0x420c0000u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = _cfg_rd32(r11);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r5 = (sp) + (0x38u);
    s[2] = _cfg_rd32((r0 + 0x20u));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[1] = r2;
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x1cu), r2);
    _cfg_wr32((sp + 0x24u), r0);
    s[3] = _cfg_rd32((sp + 0x3cu));
    s[17] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[3]);
    s[3] = r1;
    r1 = 0x448ca8u;
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0x2u));
    s[0] = r0;
    r0 = 0x64u;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x46u, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_0020942c; }
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[17])));
    r1 = 0x42f00000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020942c; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0020942c; }
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020c66c; }
L_0020942c:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r5);
    r0 = 0x64u;
    _cfg_wr32((r4 + 0x88u), r5);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r4) + (0x8cu);
    r0 = (r0) + (0x1eu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_00209780;
L_00209450:;
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r9 + 0x38u));
    r1 = _cfg_rd32((r5 + 0x1c4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209480; }
L_00209470:;
    r0 = _cfg_rd8((r9 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00209638; }
    goto L_00209614;
L_00209480:;
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x268u));
    s[16] = s[0];
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002094f4; }
    r0 = _cfg_rd8((r4 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002094e0; }
    r0 = _cfg_rd32((r5 + 0x1c4u));
    r1 = _cfg_rd32((r9 + 0x38u));
    r0 = (r0) + ((r0 >> 31u));
    (void)_cfg_sub_f(r1, _cfg_asr32(r0, 1u), N, Z, C, V);
    if (N == V) { goto L_002094e0; }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    /* nop/hint */
    if (!C) { goto L_0020ce10; }
    goto L_002094f4;
L_002094e0:;
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x50u, N, Z, C, V);
    /* nop/hint */
    if (!C) { goto L_0020ce10; }
L_002094f4:;
    s[0] = _cfg_rd32((r5 + 0x274u));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0020952c; }
    r0 = _cfg_rd8((r4 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020952c; }
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = 0x49fb1cu;
    r1 = _cfg_rd16s((r1 + 0x78u));
    r1 = (0x64u) - (r1);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0020ce10; }
L_0020952c:;
    s[0] = _cfg_rd32((r5 + 0x270u));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0020ce10; }
    s[0] = _cfg_rd32((r7 + 0x18u));
    s[3] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_rd32((r5 + 0x26cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { _cfg_vcmp_f(s[0], s[1], N, Z, C, V); }
    if (Z || (N != V)) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z && (N == V)) { goto L_0020ce10; }
    r0 = _cfg_rd32((r4 + 0xa4u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0xa4u), r0);
    r1 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00209470; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020ce10; }
L_00209584:;
    r2 = _cfg_rd32((r9 + 0x38u));
    r1 = 0x0u;
    r0 = 0x3u;
    r2 = (r2) + (0x1u);
    _cfg_wr32((r9 + 0x38u), r2);
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x1u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r4 + 0x38u), r5);
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r9 + 0x49u), r5); }
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r7) + ((r0 << 3u));
    r0 = (r0) + (0x3000u);
    r2 = _cfg_rd8((r0 + 0x51u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209690; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    r1 = 0x0u;
    r0 = __h18_call_0028549c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x178u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x17du), r5);
    /* nop/hint */
    goto L_0020c8f8;
L_00209614:;
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x43160000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0020ce10; }
L_00209638:;
    r1 = 0x447600u;
    r0 = 0x0u;
    r2 = _cfg_rd32(r1);
L_00209644:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r2) + ((r1 << 7u));
    { u32 _a = (r1 + 0x34u); u32 _wb = (r1 + 0x34u); r3 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd8((r1 + 0x7du)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd32((r1 + 0x84u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_0020ce10; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00209644; }
    r5 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00253de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xa4u), r5); }
    if (Z) { goto L_0020ce10; }
    goto L_00209584;
L_00209690:;
    r2 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((r4 + 0x178u), r2);
    _cfg_wr8((r0 + 0x51u), r5);
    _cfg_wr8((r4 + 0x17du), r1);
    goto L_0020c8f8;
L_002096a4:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002096d8; }
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00209834; }
L_002096d8:;
    r1 = (r4) + (0x20u);
    r8 = (sp) + (0xcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r5 = 0x0u;
    r0 = 0x1u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x30u), r5);
    r3 = _cfg_rd32((r4 + 0x88u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = (r3) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = (r4) + (0x20u);
    _cfg_wr32((r4 + 0x28u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    if (!Z) { goto L_00209730; }
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
L_00209730:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = _cfg_rd32((r4 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020976c; }
    _cfg_wr32((r4 + 0x84u), r5);
    r0 = 0x64u;
    _cfg_wr32((r4 + 0x88u), r5);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r4) + (0x8cu);
    r0 = (r0) + (0xau);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r4 + 0x16cu), r5);
    goto L_0020ce10;
L_0020976c:;
    r1 = (r4) + (0x84u);
    r0 = 0x11u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r4 + 0x8cu), r5);
    _cfg_wr32((r4 + 0x90u), r5);
L_00209780:;
    _cfg_wr32((r4 + 0x16cu), r5);
    goto L_0020ce10;
L_00209788:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002097dc; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_002097dc; }
L_002097c4:;
    r1 = (r1) & ~(0x20u);
    r2 = 0x12u;
    r3 = 0x0u;
    _cfg_wr8(r0, r1);
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_0020ce10;
L_002097dc:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002097fc; }
    r0 = r4;
    r0 = __h18_call_00253de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209c78; }
L_002097fc:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = _cfg_rd32((r4 + 0x90u));
    r3 = _cfg_rd32((r4 + 0x16cu));
    r0 = (r0) + (0x1u);
    r2 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r1 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x16cu), r1);
    r0 = r4;
    _cfg_wr32((r4 + 0x90u), r2);
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209844; }
L_00209834:;
    r0 = 0x10u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_00209844:;
    r2 = (r4) + (0x20u);
    r8 = (sp) + (0xcu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x2u;
    r1 = 0x1u;
    s[16] = 0x420c0000u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r1);
L_0020986c:;
    r0 = 0x1f4u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x1f4u;
    _cfg_wr32((r4 + 0x98u), r1);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x94u), s[0]);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x10u));
    r3 = (sp) + (0xcu);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x9cu), s[0]);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x94u);
    r3 = (sp) + (0x1cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0x0u;
    s[0] = _cfg_rd32((sp + 0x3cu));
    r0 = (sp) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    s[0] = r1;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209910; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0020986c; }
    goto L_00209c78;
L_00209910:;
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N == V) { goto L_00209c78; }
    r2 = _cfg_rd32((r4 + 0x94u));
    { u32 _a = (r4 + 0x98u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x1cu), r2);
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r2;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0x50u);
    r5 = 0x0u;
    s[16] = 0x41700000u;
    s[17] = 0x3f800000u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    goto L_0020997c;
L_0020994c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((sp + 0x20u)); }
    if (!Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16])); }
    if (Z) { goto L_0020997c; }
L_0020995c:;
    r2 = 0x1u;
    r1 = (sp) + (0x50u);
    r0 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00209994; }
    goto L_00209988;
L_0020997c:;
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    goto L_0020995c;
L_00209988:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0020994c; }
L_00209994:;
    r5 = (sp) + (0x50u);
    r3 = 0x0u;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r12 = 0x5u;
    r5 = (r4) + (0x94u);
    _cfg_wr32((r4 + 0x88u), r3);
    _cfg_wr32((r4 + 0x84u), r12);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    goto L_0020ce10;
L_002099b8:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209a08; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r1 = (r0) + ((r1 << 2u));
    { u32 _a = (r1 + 0xf20u); u32 _wb = (r1 + 0xf20u); r0 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00209a08; }
    r0 = (r0) & ~(0x20u);
    r2 = 0x12u;
    r3 = 0x0u;
    _cfg_wr8(r1, r0);
    goto L_0020c2c0;
L_00209a08:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209a28; }
    r0 = r4;
    r0 = __h18_call_00253de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209c78; }
L_00209a28:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r3 = _cfg_rd32((r4 + 0x16cu));
    r2 = _cfg_rd32((r4 + 0x90u));
    r1 = (r0) + (0x1u);
    r0 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x16cu), r0);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r1);
    r0 = r4;
    _cfg_wr32((r4 + 0x90u), r2);
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020cdd8; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00209ae4; }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_00209ae4; }
    r3 = (sp) + (0xcu);
    r5 = (sp) + (0x1cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    s[0] = 0x420c0000u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32(r11);
    r1 = (r0) + (0x1cu);
    r0 = (r0) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (sp) + (0xcu);
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = r2;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x44960000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_00209bfc; }
L_00209ae4:;
    r2 = (r4) + (0x20u);
    r5 = (sp) + (0xcu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1u;
    r1 = 0x2u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr32((r4 + 0x30u), r1);
    r0 = (r4) + (0x94u);
    { u32 _b = r5;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x41f00000u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00209bfc; }
    s[3] = _cfg_rd32((r4 + 0x98u));
    s[5] = _cfg_rd32((sp + 0x10u));
    s[4] = _cfg_rd32((r4 + 0x94u));
    s[1] = _cfg_rd32((r4 + 0x9cu));
    s[6] = _cfg_rd32((sp + 0xcu));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[5] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[18] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[16] = s[0]; s[17] = s[1];
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41000000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    s[2] = 0x40a00000u;
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r0 = (r4) + (0x24u);
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[2]));
    s[1] = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0xcu), s[1]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[3]);
    s[1] = _cfg_rd32((r4 + 0x98u));
    r0 = _cfg_rd32((r4 + 0x88u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_logic_f((r0) & (0x3u), N, Z);
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (Z) { goto L_00209bd8; }
    r1 = 0x40a00000u;
    r0 = s[1];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00209c58; }
L_00209bd8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209c48; }
L_00209bfc:;
    r0 = 0x0u;
    goto L_00209c2c;
L_00209c2c:;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1eu);
    _cfg_wr32((r4 + 0x8cu), r0);
    goto L_0020ce10;
L_00209c48:;
    r3 = (sp) + (0x50u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_00209c58:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_00209c98; }
L_00209c78:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = 0x1eu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1eu);
    _cfg_wr32((r4 + 0x8cu), r0);
    goto L_0020ce10;
L_00209c98:;
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = _cfg_rd32((r4 + 0x16cu));
    (void)_cfg_sub_f(r3, 0x1eu, N, Z, C, V);
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    if (!Z) { goto L_0020ce10; }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    /* nop/hint */
    if (!C) { goto L_00209308; }
L_00209cc8:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x16cu), r0);
    goto L_0020ce10;
L_00209cd4:;
    r5 = (r4) + (0x100u);
    r0 = _cfg_rd16s((r5 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00209d10; }
L_00209d08:;
    r0 = 0x10u;
    goto L_0020c664;
L_00209d10:;
    r1 = (r4) + (0x20u);
    r10 = (sp) + (0xcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x2u;
    r8 = 0x1u;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r8);
    r0 = _cfg_rd32(r11);
    { u32 _b = r10;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    s[4] = _cfg_rd32((sp + 0xcu));
    s[3] = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (0x1cu);
    s[17] = 0x3f800000u;
    s[2] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41700000u;
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = s[16];
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    s[1] = s[16];
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    s[1] = 0x0u;
    s[16] = s[0];
    r0 = _cfg_rd32((r4 + 0x88u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[16] = _cfg_u32((-_cfg_f32(s[16]))); }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00209dc8; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
L_00209dc8:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = 0x42200000u;
    r1 = s[16];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r2 = (r4) + (0x30u);
    r1 = (~(0x0u));
    r0 = 0x4u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r8);
    }
    r0 = _cfg_rd32((r4 + 0x174u));
    r8 = 0x448ca8u;
    r0 = (r8) + ((r0 << 4u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r2 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd16((r0 + 0xcu));
    r1 = (r1) + (r2);
    r0 = (r0) - (0x1u);
    r0 = (r0) + (r1);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x174u));
    r2 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd16s((r2 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00209e44; }
    r3 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209edc; }
L_00209e44:;
    r1 = (r4) + (0x84u);
    r10 = 0x0u;
    r0 = 0x7u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd8((r5 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209ea8; }
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r0;
    r0 = 0x3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x174u));
    s[0] = r0;
    r1 = (r8) + ((r1 << 4u));
    r1 = _cfg_rd16s((r1 + 0x6u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    goto L_00209ec4;
L_00209ea8:;
    s[0] = 0x40c00000u;
    _cfg_wr32((r4 + 0xb4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
L_00209ec4:;
    r0 = 0xb4u;
    _cfg_wr32((r4 + 0xb8u), s[0]);
    _cfg_wr32((r4 + 0xbcu), r10);
    r4 = (r4 + 0xbcu);
    _cfg_wr32((r4 + 0x10u), r0);
L_00209ed4:;
    _cfg_wr16((r5 + 0x38u), r10);
    goto L_0020ce10;
L_00209edc:;
    r2 = _cfg_rd16s((r2 + 0x8u));
    r10 = 0x0u;
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00209f88; }
    r1 = (r4) + (0x84u);
    r0 = 0xdu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd8((r5 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209f50; }
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r0;
    r0 = 0x3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x174u));
    s[0] = r0;
    r1 = (r8) + ((r1 << 4u));
    r1 = _cfg_rd16s((r1 + 0xau));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    goto L_00209f6c;
L_00209f50:;
    s[0] = 0x40c00000u;
    _cfg_wr32((r4 + 0xb4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
L_00209f6c:;
    r0 = 0xf0u;
    _cfg_wr32((r4 + 0xd8u), s[0]);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r4 + 0xf4u), r1);
    r4 = (r4 + 0xf4u);
    _cfg_wr32((r4 + 0x8u), r10);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_00209ed4;
L_00209f88:;
    r1 = (r4) + (0x84u);
    r0 = 0xfu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd8((r5 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00209fd8; }
    r0 = 0x3u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x174u));
    s[0] = r0;
    r0 = (r8) + ((r1 << 4u));
    r0 = _cfg_rd16s((r0 + 0xeu));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    _cfg_wr32((r4 + 0xb8u), s[0]);
    goto L_00209ff4;
L_00209fd8:;
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd16s((r0 + 0xeu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    _cfg_wr32((r4 + 0xb8u), s[0]);
L_00209ff4:;
    _cfg_wr32((r4 + 0xbcu), r10);
    r4 = (r4 + 0xbcu);
    r0 = 0x82u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr16((r5 + 0x38u), r10);
    goto L_0020ce10;
L_0020a008:;
    r0 = (r4) + (0x100u);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = _cfg_rd16s((r0 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a048; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_0020c2b0; }
L_0020a048:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = _cfg_rd8((r4 + 0x7du));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x88u), r0);
    if (Z) { goto L_0020a074; }
    r0 = r4;
    r0 = __h18_call_00253de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020a7d0; }
L_0020a074:;
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020b9b8; }
    r1 = (r4) + (0x24u);
    r3 = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r3);
    r0 = 0x4u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    s[23] = r3;
    r1 = _cfg_rd32((r4 + 0xbcu));
    s[22] = _cfg_rd32((sp + 0x10u));
    s[21] = r2;
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = (r1) - (0x1u);
    r5 = 0x1u;
    _cfg_wr32((r4 + 0xbcu), r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x38u), r5);
    if (!Z && (N == V)) { goto L_0020a3bc; }
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0020a0ec; }
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a0f8; }
L_0020a0ec:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a15c; }
L_0020a0f8:;
    r0 = 0x12cu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[2] = 0x40400000u;
    s[3] = _cfg_rd32((r4 + 0xb4u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r4 + 0xb8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    _cfg_wr32((r4 + 0xb4u), s[0]);
L_0020a134:;
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020a1a4; }
    goto L_0020a180;
L_0020a15c:;
    r0 = _cfg_rd32((r4 + 0xb4u));
    r1 = 0x40a00000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020a7d0; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    goto L_0020a134;
L_0020a180:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = 0x451c4000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020a7d0; }
L_0020a1a4:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a220; }
L_0020a1b0:;
    r3 = (sp) + (0xcu);
    s[24] = 0x41c80000u;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r1 + 0x1cu));
    { u32 _a = (r1 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x1cu), r2);
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[0] = _cfg_rd32((sp + 0x3cu));
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[24]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    s[0] = r0;
    r0 = (sp) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[24]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020a388; }
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020a350; }
    goto L_0020a254;
L_0020a220:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = 0x453b8000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xa0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0020a1b0; }
    goto L_0020a7d0;
L_0020a254:;
    s[0] = _cfg_rd32((sp + 0x3cu));
    s[1] = _cfg_rd32((sp + 0x20u));
    r0 = 0xc1200000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0020a350; }
    r0 = (r0) + (0x80000000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020a350; }
    r0 = _cfg_rd32(r11);
    s[16] = _cfg_rd32((sp + 0x14u));
    s[17] = _cfg_rd32((sp + 0xcu));
    r2 = 0x0u;
    s[18] = _cfg_rd32((r0 + 0x20u));
    s[19] = _cfg_rd32((r0 + 0x1cu));
    s[20] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[24]));
    _cfg_wr32((sp + 0x28u), s[19]);
    _cfg_wr32((sp + 0x2cu), s[18]);
    _cfg_wr32((sp + 0x30u), s[16]);
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x2cu), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020a2e0; }
    r2 = 0x0u;
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x28u);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020a314; }
L_0020a2e0:;
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[24]));
    _cfg_wr32((sp + 0x28u), s[17]);
    _cfg_wr32((sp + 0x2cu), s[18]);
    _cfg_wr32((sp + 0x30u), s[20]);
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x2cu), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020a350; }
    goto L_0020a334;
L_0020a314:;
    r1 = 0x8u;
    _cfg_wr32((r4 + 0x84u), r1);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa8u), s[19]);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0xacu), s[18]);
    _cfg_wr32((r4 + 0xb0u), s[16]);
    goto L_0020ce10;
L_0020a334:;
    r2 = 0x0u;
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x28u);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020a368; }
L_0020a350:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xa0u), r0);
    _cfg_wr32((r4 + 0xbcu), r1);
    goto L_0020a3bc;
L_0020a368:;
    r1 = 0x8u;
    _cfg_wr32((r4 + 0x84u), r1);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa8u), s[17]);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0xacu), s[18]);
    _cfg_wr32((r4 + 0xb0u), s[20]);
    goto L_0020ce10;
L_0020a388:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa0u), r0);
    r0 = 0x2u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x2u);
    _cfg_wr32((r4 + 0xbcu), r0);
    r0 = _cfg_rd32(r11);
    r1 = (r0) + (0x1cu);
    r0 = _cfg_rd32((r0 + 0x24u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r4 + 0xc8u), r0);
    r0 = (r4) + (0xc0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_0020a3bc:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020a3f8; }
    r0 = _cfg_rd32((r4 + 0xccu));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0xccu), r0);
    if (!N) { goto L_0020a3f8; }
    r0 = _cfg_rd32((r4 + 0xb4u));
    r1 = 0x40a00000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020a3f8; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
L_0020a3f8:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (N == V) { _cfg_wr32((r4 + 0x30u), r5); }
    if (N == V) { _cfg_wr32((r4 + 0x38u), r5); }
    if (N == V) { goto L_0020a49c; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xc0u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r4 + 0xc0u));
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r4 + 0xc8u));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41200000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    s[16] = 0x3c8efa35u;
    _cfg_wr32((r4 + 0x2cu), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_rd32((sp + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x14u), s[1]);
L_0020a49c:;
    s[18] = s[21];
    s[17] = s[22];
    s[16] = s[23];
    r10 = 0x42480000u;
    r5 = 0x0u;
L_0020a4b0:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_0020a58c; }
    r0 = (r5) + ((r5 << 1u));
    r8 = (r7) + ((r0 << 7u));
    { u32 _a = (r8 + 0x34u); u32 _wb = (r8 + 0x34u); r0 = _cfg_rd8(_a); r8 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a58c; }
    r0 = (r8) + (0x20u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0020a51c; }
    s[0] = 0x3f800000u;
    goto L_0020a528;
L_0020a51c:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_0020a58c; }
L_0020a528:;
    s[3] = _cfg_rd32((r8 + 0x20u));
    s[2] = _cfg_rd32((r8 + 0x24u));
    s[1] = _cfg_rd32((r8 + 0x28u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[16]));
    s[5] = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = 0x40a00000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[1]);
    s[1] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x14u), s[0]);
    goto L_0020a598;
L_0020a58c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0020a4b0; }
L_0020a598:;
    s[0] = _cfg_rd32((sp + 0x10u));
    s[1] = 0x40a00000u;
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    r3 = (sp) + (0x50u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((sp + 0x6cu));
    r1 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd16((r0 + 0x38u));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (!Z && (N == V)) { goto L_0020a60c; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00253814(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x6cu));
    r0 = (r0) + (0x9u);
    _cfg_wr16((r1 + 0x38u), r0);
L_0020a60c:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
L_0020a618:;
    r0 = (r4) + (0x20u);
    s[3] = 0x42c80000u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r4 + 0x168u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    r0 = __h18_call_0025c064(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0020ce10;
L_0020a63c:;
    r0 = (r4) + (0x100u);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = _cfg_rd16s((r0 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a67c; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_0020c2b0; }
L_0020a67c:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = _cfg_rd8((r4 + 0x7du));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x88u), r0);
    if (Z) { goto L_0020a6a8; }
    r0 = r4;
    r0 = __h18_call_00253de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020a7d0; }
L_0020a6a8:;
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020b9b8; }
    goto L_0020a6c8;
L_0020a6c0:;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_0020a6c8:;
    r1 = (r4) + (0x24u);
    r3 = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r3);
    r0 = 0x4u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    s[16] = r3;
    r1 = _cfg_rd32((r4 + 0xbcu));
    s[17] = _cfg_rd32((sp + 0x10u));
    s[18] = r2;
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = (r1) - (0x1u);
    r5 = 0x1u;
    _cfg_wr32((r4 + 0xbcu), r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x38u), r5);
    if (!Z && (N == V)) { goto L_0020a87c; }
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0020a72c; }
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a738; }
L_0020a72c:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a788; }
L_0020a738:;
    r0 = 0x12cu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[2] = 0x40400000u;
    s[3] = _cfg_rd32((r4 + 0xb4u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r4 + 0xb8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    _cfg_wr32((r4 + 0xb4u), s[0]);
L_0020a774:;
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020a7e8; }
    goto L_0020a7ac;
L_0020a788:;
    r0 = _cfg_rd32((r4 + 0xb4u));
    r1 = 0x40a00000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020a7d0; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    goto L_0020a774;
L_0020a7ac:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x451c4000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020a7e8; }
L_0020a7d0:;
    r2 = _cfg_rd32((r9 + 0x3cu));
    r0 = 0x9u;
    r1 = 0x0u;
    r2 = (r2) - (0x1u);
    _cfg_wr32((r9 + 0x3cu), r2);
    goto L_0020a6c0;
L_0020a7e8:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020a8c4; }
L_0020a7f4:;
    r3 = (sp) + (0xcu);
    s[0] = 0x41c80000u;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32(r11);
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x1cu), r2);
    _cfg_wr32((sp + 0x24u), r0);
    s[1] = _cfg_rd32((sp + 0x3cu));
    r2 = 0x0u;
    r0 = (sp) + (0x1cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = r1;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020a8a0; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa0u), r0);
    r0 = 0x2u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r4) + (0xa8u);
    r8 = (r4) + (0xbcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x2u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
L_0020a87c:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xa8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0xb4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0020a8f8; }
L_0020a8a0:;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0xa0u), r1);
    r0 = 0x7u;
    _cfg_wr32((r4 + 0xbcu), r1);
    goto L_0020a6c0;
L_0020a8c4:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = 0x453b8000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xa0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0020a7f4; }
    goto L_0020a7d0;
L_0020a8f8:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020a934; }
    r0 = _cfg_rd32((r4 + 0xccu));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0xccu), r0);
    if (!N) { goto L_0020a934; }
    r1 = 0x40a00000u;
    r0 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020a934; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xb4u), s[0]);
L_0020a934:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (N == V) { _cfg_wr32((r4 + 0x30u), r5); }
    if (N == V) { _cfg_wr32((r4 + 0x38u), r5); }
    if (N == V) { goto L_0020a9d8; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xc0u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r4 + 0xc0u));
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r4 + 0xc8u));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41200000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    s[19] = 0x3c8efa35u;
    _cfg_wr32((r4 + 0x2cu), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_rd32((sp + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x14u), s[1]);
L_0020a9d8:;
    r10 = 0x42480000u;
    r5 = 0x0u;
L_0020a9e0:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_0020aa98; }
    r0 = (r5) + ((r5 << 1u));
    r8 = (r7) + ((r0 << 7u));
    { u32 _a = (r8 + 0x34u); u32 _wb = (r8 + 0x34u); r0 = _cfg_rd8(_a); r8 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020aa98; }
    r0 = (r8) + (0x20u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0020aa28; }
    s[0] = 0x3f800000u;
    goto L_0020aa34;
L_0020aa28:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_0020aa98; }
L_0020aa34:;
    s[1] = _cfg_rd32((r8 + 0x28u));
    r8 = (r8) + (0x20u);
    s[5] = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    { u32 _b = r8;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = 0x40a00000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[1]);
    s[1] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x14u), s[0]);
    goto L_0020aaa4;
L_0020aa98:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0020a9e0; }
L_0020aaa4:;
    s[0] = _cfg_rd32((sp + 0x10u));
    s[1] = 0x40a00000u;
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    r3 = (sp) + (0x50u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((sp + 0x6cu));
    r1 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd16((r0 + 0x38u));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (!Z && (N == V)) { goto L_0020ab18; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00253814(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r0) + (0x9u);
    r0 = _cfg_rd32((sp + 0x6cu));
    _cfg_wr16((r0 + 0x38u), r1);
L_0020ab18:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    goto L_0020a618;
L_0020ab28:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00209d08; }
    r1 = (r4) + (0x20u);
    r5 = (sp) + (0xcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd8((r4 + 0x7du));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ab94; }
L_0020ab84:;
    r0 = 0xau;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_0020ab94:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ab84; }
    r0 = 0x12u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_0020abbc:;
    r5 = (r4) + (0x100u);
    r0 = _cfg_rd16s((r5 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020cdd8; }
    r0 = _cfg_rd8((r4 + 0x7du));
    r1 = _cfg_rd32((r4 + 0x88u));
    r2 = 0x6u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ac6c; }
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x38u), r0);
    (void)_cfg_sub_f(r1, 0xfu, N, Z, C, V);
    _cfg_wr32((r4 + 0x30u), r2);
    if (Z || (N != V)) { goto L_0020ce10; }
    r1 = _cfg_rd32((r4 + 0x178u));
    r0 = 0x447600u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8((r5 + 0x7cu)); }
    r0 = _cfg_rd32(r0);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020ac5c; }
    r2 = _cfg_rd8((r5 + 0x7du));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ad20; }
    goto L_0020ad0c;
L_0020ac5c:;
    r0 = 0xcu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_0020ac6c:;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x38u), r0);
    (void)_cfg_sub_f(r1, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x30u), r2);
    if (Z || (N != V)) { goto L_0020ce10; }
    r1 = _cfg_rd32((r4 + 0x178u));
    r0 = 0x447600u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8((r5 + 0x7cu)); }
    r0 = _cfg_rd32(r0);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020ac5c; }
    r2 = _cfg_rd8((r5 + 0x7du));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ad20; }
    goto L_0020ad0c;
L_0020acac:;
    r5 = (r4) + (0x100u);
    r0 = _cfg_rd16s((r5 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = 0x2u;
    r2 = 0x6u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0x38u), r1);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    _cfg_wr32((r4 + 0x30u), r2);
    if (Z || (N != V)) { goto L_0020ce10; }
    r1 = _cfg_rd32((r4 + 0x178u));
    r0 = 0x447600u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8((r5 + 0x7cu)); }
    r0 = _cfg_rd32(r0);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020ac5c; }
    r2 = _cfg_rd8((r5 + 0x7du));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ad20; }
L_0020ad0c:;
    r0 = r1;
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x17cu), r1);
    goto L_0020ac5c;
L_0020ad20:;
    r3 = _cfg_rd32(r1);
    r2 = 0x0u;
    r3 = (r3) | (0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
    _cfg_wr8((r4 + 0x17cu), r2);
    r1 = _cfg_rd32((r4 + 0x174u));
    r0 = (r0) + ((r1 << 3u));
    r0 = (r0) + (0x3000u);
    _cfg_wr8((r0 + 0x51u), r2);
    goto L_0020ac5c;
L_0020ad54:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x88u), r0);
    if (Z || (N != V)) { goto L_0020ce10; }
    r10 = 0x447600u;
    r0 = _cfg_rd32((r4 + 0x178u));
    r5 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020adbc; }
    r1 = _cfg_rd8((r4 + 0x17du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a7aa0(r0, r1, r2, r3); }
    r0 = 0x0u;
    r8 = (r4) + (0x30u);
    _cfg_wr32((r4 + 0x178u), r0);
    r2 = (~(0x0u));
    r3 = 0x1u;
    _cfg_wr8(r4, r0);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r5) + (0x3000u);
    _cfg_wr8((r4 + 0x13cu), r0);
    _cfg_wr8((r4 + 0x13du), r0);
    r0 = _cfg_rd32((r1 + 0x38u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r1 + 0x38u), r0);
L_0020adbc:;
    r1 = _cfg_rd8((r4 + 0x50u));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr8((r4 + 0x13cu), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x13du), r0);
    if (Z) { r0 = _cfg_rd8((r4 + 0x7du)); }
    r8 = 0x1u;
    _cfg_wr8(r4, r8);
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020aee4; }
    r0 = (r4) + (0x14u);
    r3 = (r4) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x168u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x0u;
    r5 = 0x0u;
    r1 = (r4) + (0x84u);
    r0 = 0x2u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    _cfg_wr32((r4 + 0x30u), r8);
    _cfg_wr32((r4 + 0x38u), r8);
    _cfg_wr32((r4 + 0x3cu), s[1]);
    _cfg_wr8((r4 + 0x144u), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r4) + (0x8cu);
    r0 = (r0) + (0x1eu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x78u;
    _cfg_wr32((r4 + 0x16cu), r5);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1eu);
    _cfg_wr32((r4 + 0xa4u), r0);
    _cfg_wr8((r4 + 0x13cu), r5);
    r0 = (r4) + (0x8u);
    _cfg_wr8((r4 + 0x13du), r5);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x43fa0000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020aea4; }
    r0 = _cfg_rd32((r4 + 0xa4u));
    r1 = (r0) + (0x12cu);
    _cfg_wr32((r4 + 0xa4u), r1);
    goto L_0020aed8;
L_0020aea4:;
    r1 = 0x44480000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r4 + 0xa4u)); }
    if (!Z && (N == V)) { r1 = (r0) + (0xd2u); }
    if (!Z && (N == V)) { goto L_0020aed4; }
    r1 = 0x447a0000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { r1 = (r1) + (0x1c0000u); }
    if (N == V) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (N != V) { r0 = _cfg_rd32((r4 + 0xa4u)); }
    if (N != V) { r1 = (r0) + (0x96u); }
    if (N == V) { goto L_0020aed8; }
L_0020aed4:;
    _cfg_wr32((r4 + 0xa4u), r1);
L_0020aed8:;
    r0 = 0xf0u;
L_0020aedc:;
    _cfg_wr32((r4 + 0xa4u), r0);
    goto L_0020ce10;
L_0020aee4:;
    r10 = _cfg_rd32(r10);
    r5 = 0x1u;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r1 = _cfg_rd8((r1 + 0x26u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8s((r0 + 0x3au)); }
    if (!Z) { _cfg_wr32((sp + 0x4u), r1); }
    if (!Z) { r0 = _cfg_rd8s((r0 + 0x3bu)); }
    if (Z) { r0 = _cfg_rd32((r10 + 0xcu)); }
    if (Z) { _cfg_wr32((sp + 0x4u), r0); }
    if (Z) { r0 = _cfg_rd32((r10 + 0x10u)); }
    r10 = 0x447620u;
    _cfg_wr32((sp + 0x8u), r0);
L_0020af1c:;
    r2 = 0x0u;
    { u32 _a = (sp + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00253634(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x70u), r0);
    /* nop/hint */
    r0 = __h18_call_0025c294(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x74u), r0);
    /* nop/hint */
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr32((r4 + 0x170u), r0);
    r0 = _cfg_rd32((r4 + 0x74u));
    (void)_cfg_sub_f(r0, 0x3e8u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020af78; }
    r0 = 0x52au;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020af78; }
    r0 = _cfg_rd32((r4 + 0x74u));
    r0 = _cfg_rd8((r10 + r0));
    _cfg_wr32((r4 + 0x174u), r0);
    goto L_0020af80;
L_0020af78:;
    r0 = r8;
    _cfg_wr32((r4 + 0x174u), r8);
L_0020af80:;
    /* nop/hint */
    r0 = __h18_call_00256790(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020af9c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020af1c; }
L_0020af9c:;
    r0 = (r4) + (0x14u);
    r3 = (r4) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x168u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x0u;
    r5 = 0x0u;
    r1 = (r4) + (0x84u);
    r0 = 0x2u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    _cfg_wr32((r4 + 0x30u), r8);
    _cfg_wr32((r4 + 0x38u), r8);
    _cfg_wr32((r4 + 0x3cu), s[1]);
    _cfg_wr8((r4 + 0x144u), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r4) + (0x8cu);
    r0 = (r0) + (0x1eu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x78u;
    _cfg_wr32((r4 + 0x16cu), r5);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1eu);
    _cfg_wr32((r4 + 0xa4u), r0);
    _cfg_wr8((r4 + 0x13cu), r5);
    r0 = (r4) + (0x8u);
    _cfg_wr8((r4 + 0x13du), r5);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x43fa0000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r4 + 0xa4u)); }
    if (N != V) { r0 = (r0) + (0x12cu); }
    if (N != V) { goto L_0020aedc; }
    r1 = 0x44480000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r4 + 0xa4u)); }
    if (!Z && (N == V)) { r0 = (r0) + (0xd2u); }
    if (!Z && (N == V)) { goto L_0020aedc; }
    r1 = 0x447a0000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { r1 = (r1) + (0x1c0000u); }
    if (N == V) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (N != V) { r0 = _cfg_rd32((r4 + 0xa4u)); }
    if (N != V) { r0 = (r0) + (0x96u); }
    if (N == V) { goto L_0020ce10; }
    goto L_0020aedc;
L_0020b080:;
    r0 = (r4) + (0x100u);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = _cfg_rd16s((r0 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020b0c0; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_0020c2b0; }
L_0020b0c0:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020b9b8; }
    r1 = (r4) + (0x20u);
    r8 = (sp) + (0xcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = 0x4u;
    r5 = 0x1u;
    s[16] = r1;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[17] = r2;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r5);
    r0 = _cfg_rd32((sp + 0x6cu));
    s[18] = r3;
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020b140; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = 0x44e10000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020a7d0; }
L_0020b140:;
    r0 = _cfg_rd32((r4 + 0xfcu));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0xfcu), r0);
    if (!Z && (N == V)) { goto L_0020b674; }
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0020b170; }
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020b1bc; }
L_0020b170:;
    r0 = _cfg_rd32((r4 + 0xd4u));
    r1 = 0x40a00000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020a7d0; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
    goto L_0020b1f8;
L_0020b1bc:;
    r0 = 0x12cu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[2] = 0x40400000u;
    s[3] = _cfg_rd32((r4 + 0xd4u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r4 + 0xd8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0020b1f8:;
    r0 = (r4) + (0x20u);
    s[3] = _cfg_rd32((r7 + 0x24u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287ce0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xf8u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x20u));
    s[2] = _cfg_rd32((r4 + 0xd4u));
    s[1] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0xdcu), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    r0 = s[0];
    if (!C) { _cfg_wr32((r4 + 0xdcu), s[0]); }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { s[0] = 0x3f800000u; }
    r0 = (r4) + (0x20u);
    _cfg_wr32((r4 + 0xdcu), s[0]);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xe0u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xdcu));
    r0 = 0x42200000u;
    r3 = (sp) + (0x38u);
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    s[21] = 0x41c80000u;
    r1 = s[1];
    _cfg_wr32((r4 + 0xe4u), s[1]);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = 0x42200000u; }
    r0 = (r7) + (0x18u);
    _cfg_wr32((r4 + 0xe4u), s[1]);
    s[2] = _cfg_rd32((r7 + 0x28u));
    s[0] = _cfg_rd32((r7 + 0x2cu));
    s[3] = _cfg_rd32((r7 + 0x30u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r7 + 0x14u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = (r7) + (0x14u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0xe8u), s[1]);
    _cfg_wr32((r4 + 0xecu), s[0]);
    _cfg_wr32((r4 + 0xf0u), s[2]);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0xe8u);
    r3 = (sp) + (0x1cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (sp) + (0x5cu);
    s[0] = _cfg_rd32((sp + 0x3cu));
    r0 = (sp) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    s[0] = r1;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020b324; }
    r3 = (sp) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0xe8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_0020b324:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    r1 = 0x44960000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020b388; }
    r1 = (r1) - (0x9c0000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020b354; }
    r0 = _cfg_rd32((r4 + 0xf8u));
    r1 = 0x42a00000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020b398; }
    goto L_0020b388;
L_0020b354:;
    r0 = _cfg_rd32((r4 + 0xd4u));
    r1 = 0x41700000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020b398; }
    r0 = (r4) + (0xe8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0xe0u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0020b398; }
L_0020b388:;
    r0 = (r7) + (0x14u);
    r3 = (r4) + (0xe8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_0020b398:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    r1 = 0x453b8000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xa0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_0020a7d0; }
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0xe8u);
    r3 = (sp) + (0x1cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0x0u;
    s[0] = _cfg_rd32((sp + 0x3cu));
    r0 = (sp) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    s[0] = r1;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020b65c; }
    r0 = _cfg_rd32((r4 + 0xa0u));
    r8 = 0x0u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xa0u), r0);
    r0 = (r7) + (0x14u);
    _cfg_wr32((r4 + 0xfcu), r8);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    s[1] = 0x3c8efa35u;
    r3 = (sp) + (0xcu);
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x1cu);
    s[0] = s[19];
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[20] = 0x42c80000u;
    s[1] = _cfg_rd32((sp + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = s[19];
    _cfg_wr32((sp + 0x1cu), s[1]);
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x24u));
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    r0 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x24u), s[1]);
    s[0] = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020b640; }
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020b618; }
    r10 = (sp) + (0xcu);
    r0 = 0xc1200000u;
    { u32 _b = r10;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r10 = (sp) + (0x38u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r7) + (0x14u);
    r10 = (sp) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[1] = r2;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[0] = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    _cfg_wr32((sp + 0x20u), s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0020b618; }
    r0 = (r0) + (0x80000000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020b618; }
    r0 = _cfg_rd32(r11);
    s[16] = _cfg_rd32((sp + 0x14u));
    s[17] = _cfg_rd32((sp + 0xcu));
    r2 = 0x0u;
    s[18] = _cfg_rd32((r0 + 0x20u));
    s[19] = _cfg_rd32((r0 + 0x1cu));
    s[20] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x28u), s[19]);
    _cfg_wr32((sp + 0x2cu), s[18]);
    _cfg_wr32((sp + 0x30u), s[16]);
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x2cu), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020b580; }
    r2 = 0x0u;
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x28u);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020b5e0; }
L_0020b580:;
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x28u), s[17]);
    _cfg_wr32((sp + 0x2cu), s[18]);
    _cfg_wr32((sp + 0x30u), s[20]);
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x2cu), s[0]);
    goto L_0020b5cc;
L_0020b5cc:;
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020b618; }
    goto L_0020b5fc;
L_0020b5e0:;
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0xa8u), s[19]);
    _cfg_wr32((r4 + 0x88u), r8);
    _cfg_wr32((r4 + 0xacu), s[18]);
    _cfg_wr32((r4 + 0xb0u), s[16]);
    goto L_0020ce10;
L_0020b5fc:;
    r2 = 0x0u;
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x28u);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020b624; }
L_0020b618:;
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x38u), r5);
    goto L_0020ce10;
L_0020b624:;
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0xa8u), s[17]);
    _cfg_wr32((r4 + 0x88u), r8);
    _cfg_wr32((r4 + 0xacu), s[18]);
    _cfg_wr32((r4 + 0xb0u), s[20]);
    goto L_0020ce10;
L_0020b640:;
    r3 = (sp) + (0x1cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0xe8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0xecu), r0);
    goto L_0020b674;
L_0020b65c:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa0u), r0);
    r0 = 0x2u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x2u);
    _cfg_wr32((r4 + 0xfcu), r0);
L_0020b674:;
    r0 = _cfg_rd32((r4 + 0x100u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x100u), r0);
    if (!N) { goto L_0020b6a4; }
    r0 = _cfg_rd32((r4 + 0xd4u));
    r1 = 0x40a00000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020b6a4; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0020b6a4:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xe8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020b708; }
    s[3] = _cfg_rd32((r4 + 0xe8u));
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r4 + 0xf0u));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41200000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0xf4u));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xf4u), s[0]);
L_0020b708:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    r1 = 0x43c80000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xa0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0020b780; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r7 + 0x14u));
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r7 + 0x1cu));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x40a00000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    /* nop/hint */
    goto L_0020b7cc;
L_0020b780:;
    s[1] = _cfg_rd32((r4 + 0xf4u));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[2] = 0x40a00000u;
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    s[1] = _cfg_rd32((r4 + 0xf4u));
    r0 = __h18_call_0027f150(r0, r1, r2, r3);
    r1 = 0x41200000u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020b7cc; }
    r0 = _cfg_rd32((r4 + 0xd4u));
    r1 = (r1) - (0x800000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020b7cc; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0020b7cc:;
    s[0] = _cfg_rd32((r4 + 0xf4u));
    s[19] = 0x3c8efa35u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xd4u));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[0] = _cfg_rd32((r4 + 0xf4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xd4u));
    s[1] = _cfg_rd32((sp + 0x14u));
    r10 = 0x42480000u;
    r5 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x14u), s[1]);
L_0020b810:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_0020b8c8; }
    r0 = (r5) + ((r5 << 1u));
    r8 = (r7) + ((r0 << 7u));
    { u32 _a = (r8 + 0x34u); u32 _wb = (r8 + 0x34u); r0 = _cfg_rd8(_a); r8 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020b8c8; }
    r0 = (r8) + (0x20u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0020b858; }
    s[0] = 0x3f800000u;
    goto L_0020b864;
L_0020b858:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_0020b8c8; }
L_0020b864:;
    s[3] = _cfg_rd32((r8 + 0x20u));
    s[2] = _cfg_rd32((r8 + 0x24u));
    s[1] = _cfg_rd32((r8 + 0x28u));
    s[4] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[16]));
    s[5] = 0x3f800000u;
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = 0x40a00000u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[1]);
    s[1] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x14u), s[0]);
    goto L_0020b8d4;
L_0020b8c8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0020b810; }
L_0020b8d4:;
    s[0] = _cfg_rd32((sp + 0x10u));
    s[1] = 0x40a00000u;
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    r3 = (sp) + (0x50u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = _cfg_rd16((r0 + 0x38u));
    r0 = (r0) - (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32((sp + 0x6cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16((r0 + 0x38u), r1);
    if (!Z && (N == V)) { goto L_0020b948; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00253814(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x6cu));
    r0 = (r0) + (0x9u);
    _cfg_wr16((r1 + 0x38u), r0);
L_0020b948:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    goto L_0020a618;
L_0020b958:;
    r0 = (r4) + (0x100u);
    _cfg_wr32((sp + 0x70u), r0);
    r0 = _cfg_rd16s((r0 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020b998; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_0020c2b0; }
L_0020b998:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020b9ec; }
L_0020b9b8:;
    r2 = _cfg_rd32((r9 + 0x3cu));
    r0 = 0x10u;
    r1 = 0x0u;
    r2 = (r2) - (0x1u);
    _cfg_wr32((r9 + 0x3cu), r2);
    goto L_0020a6c0;
L_0020b9ec:;
    r1 = (r4) + (0x24u);
    r3 = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r5 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r3);
    r0 = 0x4u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x1u;
    s[17] = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r1);
    r0 = _cfg_rd32((sp + 0x70u));
    s[16] = r3;
    s[18] = r2;
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020ba54; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = 0x44e10000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020a7d0; }
L_0020ba54:;
    r0 = _cfg_rd32((r4 + 0xfcu));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0xfcu), r0);
    if (!Z && (N == V)) { goto L_0020bc04; }
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0020ba84; }
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020baa8; }
L_0020ba84:;
    r0 = _cfg_rd32((r4 + 0xd4u));
    r1 = 0x40a00000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020a7d0; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
    goto L_0020bae4;
L_0020baa8:;
    r0 = 0x12cu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[2] = 0x40400000u;
    s[3] = _cfg_rd32((r4 + 0xd4u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r4 + 0xd8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0020bae4:;
    r0 = (r4) + (0x20u);
    s[3] = _cfg_rd32((r7 + 0x24u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287ce0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xf8u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x20u));
    s[2] = _cfg_rd32((r4 + 0xd4u));
    s[1] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0xdcu), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    r0 = s[0];
    if (!C) { _cfg_wr32((r4 + 0xdcu), s[0]); }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { s[0] = 0x3f800000u; }
    r0 = (r4) + (0x20u);
    _cfg_wr32((r4 + 0xdcu), s[0]);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xe0u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xdcu));
    r0 = 0x42200000u;
    r2 = (r4) + (0xa8u);
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    r1 = s[1];
    _cfg_wr32((r4 + 0xe4u), s[1]);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r1 = 0x453b8000u;
    r0 = s[0];
    if (!Z && (N == V)) { s[1] = 0x42200000u; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = (r4) + (0xe8u);
    _cfg_wr32((r4 + 0xe4u), s[1]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xa0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_0020a7d0; }
    r3 = (sp) + (0xcu);
    s[0] = 0x41c80000u;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r7) + (0x14u);
    r3 = (sp) + (0x1cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0x0u;
    s[1] = _cfg_rd32((sp + 0x3cu));
    r0 = (sp) + (0x1cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = r1;
    r1 = (sp) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020bc28; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa0u), r0);
    r0 = 0x2u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x2u);
    _cfg_wr32((r4 + 0xbcu), r0);
L_0020bc04:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xa8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0xd4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0020bc3c; }
L_0020bc28:;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0xa0u), r1);
    r0 = 0xdu;
    _cfg_wr32((r4 + 0xbcu), r1);
    goto L_0020a6c0;
L_0020bc3c:;
    r0 = _cfg_rd32((r4 + 0x100u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x100u), r0);
    if (!N) { goto L_0020bc6c; }
    r1 = 0x40a00000u;
    r0 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020bc6c; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0020bc6c:;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xe8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020bcd0; }
    s[3] = _cfg_rd32((r4 + 0xe8u));
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r4 + 0xf0u));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41200000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0xf4u));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xf4u), s[0]);
L_0020bcd0:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    r1 = 0x43c80000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xa0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0020bd48; }
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r7 + 0x14u));
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r7 + 0x1cu));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x40a00000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    /* nop/hint */
    goto L_0020bd94;
L_0020bd48:;
    s[1] = _cfg_rd32((r4 + 0xf4u));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[2] = 0x40a00000u;
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    s[1] = _cfg_rd32((r4 + 0xf4u));
    r0 = __h18_call_0027f150(r0, r1, r2, r3);
    r1 = 0x41200000u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020bd94; }
    r0 = _cfg_rd32((r4 + 0xd4u));
    r1 = (r1) - (0x800000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020bd94; }
    s[0] = r0;
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0020bd94:;
    s[0] = _cfg_rd32((r4 + 0xf4u));
    s[19] = 0x3c8efa35u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xd4u));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[0] = _cfg_rd32((r4 + 0xf4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xd4u));
    s[1] = _cfg_rd32((sp + 0x14u));
    r10 = 0x42480000u;
    r5 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x14u), s[1]);
L_0020bdd8:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_0020beb0; }
    r0 = (r5) + ((r5 << 1u));
    r8 = (r7) + ((r0 << 7u));
    { u32 _a = (r8 + 0x34u); u32 _wb = (r8 + 0x34u); r0 = _cfg_rd8(_a); r8 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020beb0; }
    r0 = (r8) + (0x20u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0020be40; }
    s[0] = 0x3f800000u;
    goto L_0020be4c;
L_0020be40:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_0020beb0; }
L_0020be4c:;
    s[1] = _cfg_rd32((r8 + 0x28u));
    r8 = (r8) + (0x20u);
    s[5] = 0x3f800000u;
    { u32 _b = r8;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[17]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = 0x40a00000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[1]);
    s[1] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x14u), s[0]);
    goto L_0020bebc;
L_0020beb0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0020bdd8; }
L_0020bebc:;
    s[0] = _cfg_rd32((sp + 0x10u));
    s[1] = 0x40a00000u;
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    r3 = (sp) + (0x50u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((sp + 0x70u));
    r1 = _cfg_rd32((sp + 0x70u));
    r0 = _cfg_rd16((r0 + 0x38u));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (!Z && (N == V)) { goto L_0020bf30; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00253814(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x70u));
    r0 = (r0) + (0x9u);
    _cfg_wr16((r1 + 0x38u), r0);
L_0020bf30:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    goto L_0020a618;
L_0020bf40:;
    r5 = (r4) + (0x100u);
    r0 = _cfg_rd16s((r5 + 0x3au));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020bf7c; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { goto L_0020c2b0; }
L_0020bf7c:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020b9b8; }
    r1 = (r4) + (0x24u);
    r3 = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r3);
    s[18] = r3;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x4u;
    r2 = _cfg_rd32((r4 + 0xbcu));
    s[17] = _cfg_rd32((sp + 0x10u));
    s[16] = _cfg_rd32((sp + 0x14u));
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x30u), r0);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    _cfg_wr32((r4 + 0x38u), r1);
    if (N == V) { goto L_0020c018; }
    r2 = _cfg_rd32(r11);
    r3 = (r4) + (0xc0u);
    r2 = (r2) + (0x1cu);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[3] = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (sp) + (0xcu);
    s[5] = r2;
    s[4] = r1;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd0u), s[0]);
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xbcu), r0);
L_0020c018:;
    r0 = _cfg_rd32((r4 + 0xccu));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0xccu), r0);
    if (N) { goto L_0020a7d0; }
    r0 = _cfg_rd8((r5 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020a7d0; }
    s[1] = _cfg_rd32((r4 + 0xd0u));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[2] = 0x41700000u;
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    r3 = (sp) + (0xcu);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x38u);
    s[20] = 0x3c8efa35u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[0] = _cfg_rd32((r4 + 0xd0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[19] = 0x42c80000u;
    s[1] = _cfg_rd32((sp + 0x38u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    _cfg_wr32((sp + 0x38u), s[1]);
    s[0] = _cfg_rd32((r4 + 0xd0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x40u));
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = 0x41c80000u;
    r0 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x40u), s[1]);
    _cfg_wr32((sp + 0x1cu), s[18]);
    _cfg_wr32((sp + 0x20u), s[17]);
    _cfg_wr32((sp + 0x24u), s[16]);
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020a7d0; }
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_rd32((sp + 0x14u));
    s[3] = 0x40a00000u;
    r2 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    r1 = (sp) + (0x50u);
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x14u), s[1]);
    s[0] = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = __h18_call_0025387c(r0, r1, r2, r3);
    r3 = (sp) + (0x50u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd16((r5 + 0x38u));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r5 + 0x38u), r0);
    if (!Z && (N == V)) { goto L_0020c170; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00253814(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x5u);
    _cfg_wr16((r5 + 0x38u), r0);
L_0020c170:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r4 + 0x168u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[19]));
    r0 = __h18_call_0025c064(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0020ce10;
L_0020c1a8:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020c1e8; }
    r0 = (r4) + (0x20u);
    r5 = (r4) + (0x40u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = 0xau;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
L_0020c1e8:;
    r12 = _cfg_rd32((r4 + 0x88u));
    r2 = _cfg_rd32((r4 + 0x40u));
    r3 = 0x1u;
    { u32 _a = (r4 + 0x44u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r5 = 0x5u;
    _cfg_wr32((r4 + 0x38u), r3);
    r12 = (r12) + (0x1u);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x88u), r12);
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0xcu), r2);
    r0 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020c260; }
    s[0] = r0;
    s[1] = r2;
    r1 = _cfg_rd32((r4 + 0x88u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (!Z) { s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2])); }
    if (Z) { s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2])); }
    _cfg_wr32((sp + 0xcu), s[1]);
    s[1] = _cfg_rd32((sp + 0x14u));
    if (!Z) { s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0])); }
    if (Z) { s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0])); }
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x4cu), r0);
L_0020c260:;
    r3 = (sp) + (0xcu);
    r4 = (r4) + (0x20u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    goto L_0020ce10;
L_0020c274:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020c2c8; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_0020c2c8; }
L_0020c2b0:;
    r1 = (r1) & ~(0x20u);
    r2 = 0x12u;
    r3 = 0x0u;
    _cfg_wr8(r0, r1);
L_0020c2c0:;
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_0020ce10;
L_0020c2c8:;
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020cdd8; }
    goto L_0020ce10;
L_0020c2e0:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = 0x1u;
    r2 = 0x6u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0x38u), r1);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x30u), r2);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r1 = (r6) + ((r6 << 2u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r0 + 0xf20u));
    r1 = (r1) & ~(0x20u);
    _cfg_wr8((r0 + 0xf20u), r1);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd16s((r0 + 0x2cu));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd16s((r0 + 0x2eu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xf00u);
    r0 = _cfg_rd16s((r0 + 0x30u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = _cfg_rd32((r4 + 0x54u));
    r2 = _cfg_rd32((r7 + 0xcu));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd16s((r0 + 0x32u));
    r3 = _cfg_rd8s((r0 + 0x21u));
    s[0] = r1;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (!Z) { goto L_0020c40c; }
    r0 = _cfg_rd8s((r0 + 0x22u));
    r1 = _cfg_rd32((r7 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0020c40c; }
    { u32 _a = (sp + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_rd32((sp + 0x14u));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x2cu), s[1]);
    _cfg_wr32((r4 + 0x88u), r0);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x84u), r1);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r4 + 0x10u), s[0]);
    r0 = r2;
    r1 = r3;
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r12 = s[0];
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = (r4) + (0x20u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    goto L_0020ce10;
L_0020c40c:;
    r1 = (r4) + (0x84u);
    r5 = 0x0u;
    r0 = 0x13u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r4) + (0x8cu);
    r0 = (r0) + (0x1eu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x96u;
    _cfg_wr32((r4 + 0x16cu), r5);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xa4u), r0);
    _cfg_wr8((r4 + 0x13cu), r5);
    _cfg_wr8((r4 + 0x13du), r5);
    goto L_0020ce10;
L_0020c450:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 2u));
    { u32 _a = (r1 + 0xf20u); u32 _wb = (r1 + 0xf20u); r2 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_logic_f((r2) & (0x20u), N, Z);
    if (Z) { goto L_0020ce10; }
    r0 = (r2) & ~(0x20u);
    _cfg_wr8(r1, r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd16s((r0 + 0x2cu));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd16s((r0 + 0x2eu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x10u), s[0]);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xf00u);
    r0 = _cfg_rd16s((r0 + 0x30u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = _cfg_rd32((r4 + 0x54u));
    r2 = _cfg_rd32((r7 + 0xcu));
    r1 = (r0) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd16s((r0 + 0x32u));
    r3 = _cfg_rd8s((r0 + 0x21u));
    s[0] = r1;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (!Z) { goto L_0020ce10; }
    r0 = _cfg_rd8s((r0 + 0x22u));
    r1 = _cfg_rd32((r7 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0020ce10; }
    r2 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x10u));
    r12 = _cfg_rd32((sp + 0xcu));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x2cu), s[0]);
    _cfg_wr32((r4 + 0x88u), r0);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x8u), r12);
    _cfg_wr32((r4 + 0x84u), r1);
    _cfg_wr32((r4 + 0xcu), r3);
    _cfg_wr32((r4 + 0x10u), r2);
    r0 = r12;
    r1 = r3;
    _cfg_wr32((r4 + 0x28u), r2);
    r4 = (r4) + (0x14u);
    r3 = r0;
    r12 = r1;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    goto L_0020ce10;
L_0020c56c:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r3 = _cfg_rd32((r4 + 0x88u));
    r1 = (r4) + (0x20u);
    r0 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r3 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r3);
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr8((r4 + 0x13du), r0);
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020cdd8; }
    r0 = (sp) + (0xcu);
    r5 = (sp) + (0x38u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r11);
    s[0] = 0x420c0000u;
    s[4] = r2;
    s[1] = _cfg_rd32((r0 + 0x20u));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r0) + (0x1cu);
    r5 = (sp) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[2] = _cfg_rd32((sp + 0x3cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    r1 = s[1];
    _cfg_wr32((sp + 0x3cu), s[2]);
    s[2] = r2;
    r2 = 0x42f00000u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    if (N == V) { goto L_0020c660; }
    r0 = (r0) + (0x1cu);
    s[5] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_rd32((sp + 0xcu));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x44bb8000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020c660; }
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020c66c; }
L_0020c660:;
    r0 = 0x15u;
L_0020c664:;
    r1 = 0x0u;
    goto L_0020a6c0;
L_0020c66c:;
    r1 = _cfg_rd32((r9 + 0x3cu));
    r0 = 0x0u;
    r2 = 0x6u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r9 + 0x3cu), r1);
    _cfg_wr32((r4 + 0xa0u), r0);
    _cfg_wr32((r4 + 0x84u), r2);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x16cu), r0);
    _cfg_wr32((r4 + 0x140u), r0);
    goto L_0020ce10;
L_0020c69c:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020c6d0; }
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0020cdd8; }
L_0020c6d0:;
    r1 = _cfg_rd32((r4 + 0x88u));
    r0 = 0x3u;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x38u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x30u), r5);
    if (Z) { goto L_0020c6fc; }
L_0020c6ec:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0020c748; }
    goto L_0020c73c;
L_0020c6fc:;
    r0 = r4;
    r0 = __h18_call_002dfad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x13du), r0); }
    if (!Z) { goto L_0020c6ec; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    r0 = 0x1eu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1eu);
    _cfg_wr32((r4 + 0x8cu), r0);
    sp = (sp) + (0x84u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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
L_0020c73c:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
L_0020c748:;
    r0 = _cfg_rd32((r4 + 0x88u));
    r1 = 0x14u;
    r1 = (r1) + ((r6 << 1u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x88u), r0);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = (r4) + (0x20u);
    r3 = (sp) + (0x38u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[0] = 0x420c0000u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r1 + 0x1cu));
    { u32 _a = (r1 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x1cu), r2);
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[1] = _cfg_rd32((sp + 0x3cu));
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = r0;
    r0 = (sp) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020c7dc; }
    _cfg_wr32((r4 + 0x84u), r5);
    r0 = 0x1eu;
    _cfg_wr32((r4 + 0x88u), r5);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x1eu);
    _cfg_wr32((r4 + 0x8cu), r0);
    goto L_0020ce10;
L_0020c7dc:;
    r0 = _cfg_rd32((r9 + 0x3cu));
    r1 = 0x6u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x3cu), r0);
    r0 = (r4) + (0x84u);
    _cfg_wr32((r4 + 0xa0u), r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r4 + 0x90u), r5);
    _cfg_wr32((r4 + 0x16cu), r5);
    _cfg_wr32((r4 + 0x140u), r5);
    goto L_0020ce10;
L_0020c808:;
    r0 = 0x49f91cu;
    r1 = _cfg_rd32((r9 + 0x38u));
    r0 = _cfg_rd32((r0 + 0x1c4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020c964; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r7) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x44bb8000u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020c900; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa4u), r0);
    r2 = _cfg_rd32((r9 + 0x38u));
    r5 = 0x1u;
    r1 = 0x15u;
    r2 = (r2) + (0x1u);
    _cfg_wr32((r9 + 0x38u), r2);
    r2 = (r4) + (0x84u);
    r3 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r4 + 0x24u), r1);
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x28u), r1);
    _cfg_wr32((r4 + 0x38u), r3);
    _cfg_wr8((r4 + 0x13du), r5);
    r1 = _cfg_rd32((r4 + 0x174u));
    r1 = (r7) + ((r1 << 3u));
    r1 = (r1) + (0x3000u);
    r2 = _cfg_rd8((r1 + 0x51u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020c8dc; }
L_0020c8a4:;
    r0 = _cfg_rd32((r1 + 0x4cu));
    r1 = 0x0u;
    r0 = __h18_call_0028549c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x178u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x17du), r5);
    /* nop/hint */
    goto L_0020c8f8;
L_0020c8dc:;
    r1 = _cfg_rd32((r1 + 0x4cu));
    _cfg_wr32((r4 + 0x178u), r1);
    r1 = _cfg_rd32((r4 + 0x174u));
    r1 = (r7) + ((r1 << 3u));
    r1 = (r1) + (0x3000u);
    _cfg_wr8((r1 + 0x51u), r5);
    _cfg_wr8((r4 + 0x17du), r0);
L_0020c8f8:;
    _cfg_wr8((r4 + 0x17cu), r5);
    goto L_0020ce10;
L_0020c900:;
    r0 = r4;
    r0 = __h18_call_002dfad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020c964; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xa4u), r0);
    r2 = _cfg_rd32((r9 + 0x38u));
    r3 = 0x3u;
    r5 = 0x1u;
    r2 = (r2) + (0x1u);
    _cfg_wr32((r9 + 0x38u), r2);
    r2 = (r4) + (0x84u);
    _cfg_wr32((r4 + 0x30u), r0);
    r1 = 0x15u;
    _cfg_wr32((r4 + 0x38u), r3);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr8((r4 + 0x13du), r5);
    r1 = _cfg_rd32((r4 + 0x174u));
    r1 = (r7) + ((r1 << 3u));
    r1 = (r1) + (0x3000u);
    r2 = _cfg_rd8((r1 + 0x51u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020c8dc; }
    goto L_0020c8a4;
L_0020c964:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    goto L_0020ce10;
L_0020c974:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ca60; }
L_0020c994:;
    r5 = _cfg_rd32((r4 + 0x88u));
    r2 = (r4) + (0x20u);
    r0 = 0x3u;
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r5 = (r5) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r5);
    r5 = (sp) + (0xcu);
    r1 = 0x1u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr32((r4 + 0x30u), r0);
    s[0] = _cfg_rd32((r4 + 0x124u));
    r0 = _cfg_rd32((r4 + 0x88u));
    _cfg_wr32((r4 + 0x38u), r1);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020cae8; }
    s[0] = r0;
    r1 = (r4) + (0x128u);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r1 = (r4) + (0x104u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r1 = (sp) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[0]));
    s[4] = 0x43340000u;
    _cfg_wr32((sp + 0x14u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    s[0] = _cfg_rd32((r4 + 0x88u));
    s[3] = _cfg_rd32((r4 + 0x124u));
    s[1] = 0x3c8efa35u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    s[16] = _cfg_rd32((r4 + 0x134u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x10u));
    r3 = (r4) + (0x20u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    _cfg_wr32((sp + 0x10u), s[1]);
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = s[1];
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    goto L_0020caf8;
L_0020ca60:;
    r1 = 0x49f91cu;
    r0 = _cfg_rd32((r9 + 0x38u));
    r1 = _cfg_rd32((r1 + 0x1c4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r7) + ((r0 << 3u));
    r0 = (r0) + (0x3000u);
    r1 = _cfg_rd8((r0 + 0x51u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020cab8; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    r1 = 0x0u;
    r0 = __h18_call_0028549c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x178u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_0020cad8;
L_0020cab8:;
    r2 = _cfg_rd32((r0 + 0x4cu));
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x178u), r2);
    r2 = _cfg_rd32((r4 + 0x174u));
    r2 = (r7) + ((r2 << 3u));
    r2 = (r2) + (0x3000u);
    _cfg_wr8((r2 + 0x51u), r1);
L_0020cad8:;
    _cfg_wr8((r4 + 0x17du), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x17cu), r0);
    goto L_0020c994;
L_0020cae8:;
    r0 = (r4) + (0x114u);
    r3 = (r4) + (0x20u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_0020caf8:;
    s[0] = _cfg_rd32((r4 + 0x124u));
    r1 = _cfg_rd32((r4 + 0x88u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) - (0x4u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0020cb94; }
    r0 = (r4) + (0x20u);
    r3 = (sp) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[3] = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[5] = r2;
    r0 = _cfg_rd32(r11);
    s[4] = r1;
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    s[4] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (0x1cu);
    s[3] = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[4] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[2] = 0x41200000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    /* nop/hint */
    goto L_0020cba8;
L_0020cb94:;
    s[1] = _cfg_rd32((r4 + 0x120u));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[2] = 0x40000000u;
    r0 = __h18_call_0025382c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
L_0020cba8:;
    s[0] = _cfg_rd32((r4 + 0x124u));
    r1 = _cfg_rd32((r4 + 0x88u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) - (0x4u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0020cbd0; }
    r0 = (r4) + (0x114u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002df8d4(r0, r1, r2, r3);
L_0020cbd0:;
    s[0] = _cfg_rd32((r4 + 0x124u));
    r1 = _cfg_rd32((r4 + 0x88u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0020cbf8; }
    r2 = 0x0u;
    r1 = 0x1eu;
    r0 = 0xfu;
    r0 = __h18_call_00287c44(r0, r1, r2, r3);
L_0020cbf8:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0020cc10; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
L_0020cc10:;
    s[0] = _cfg_rd32((r4 + 0x124u));
    r1 = _cfg_rd32((r4 + 0x88u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = (r4) + (0x20u);
    r3 = (sp) + (0x38u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[0] = 0x420c0000u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r1 + 0x1cu));
    { u32 _a = (r1 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x1cu), r2);
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[1] = _cfg_rd32((sp + 0x3cu));
    r2 = 0x0u;
    r1 = (sp) + (0x38u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = r0;
    r0 = (sp) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = __h18_call_0025b6e8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020cc98; }
    r0 = 0x0u;
    r1 = 0xau;
    _cfg_wr32((r4 + 0x84u), r0);
    { u32 _a = (r4 + 0x88u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0020ce10;
L_0020cc98:;
    r2 = _cfg_rd32((r9 + 0x3cu));
    r0 = 0x0u;
    r1 = 0x6u;
    r2 = (r2) + (0x1u);
    _cfg_wr32((r9 + 0x3cu), r2);
    _cfg_wr32((r4 + 0xa0u), r0);
    _cfg_wr32((r4 + 0x84u), r1);
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x88u), r1);
    _cfg_wr32((r4 + 0x16cu), r0);
    _cfg_wr32((r4 + 0x140u), r0);
    goto L_0020ce10;
L_0020ccc8:;
    r0 = 0x13au;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00253eb0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020cd9c; }
    r1 = 0x49f91cu;
    r0 = _cfg_rd32((r9 + 0x38u));
    r1 = _cfg_rd32((r1 + 0x1c4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0020ce10; }
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x174u));
    r0 = (r7) + ((r0 << 3u));
    r0 = (r0) + (0x3000u);
    r1 = _cfg_rd8((r0 + 0x51u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020cd58; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    r1 = 0x0u;
    r0 = __h18_call_0028549c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x178u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_0020cd78;
L_0020cd58:;
    r2 = _cfg_rd32((r0 + 0x4cu));
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x178u), r2);
    r2 = _cfg_rd32((r4 + 0x174u));
    r2 = (r7) + ((r2 << 3u));
    r2 = (r2) + (0x3000u);
    _cfg_wr8((r2 + 0x51u), r1);
L_0020cd78:;
    _cfg_wr8((r4 + 0x17du), r0);
    r2 = 0x1u;
    r0 = 0x3u;
    _cfg_wr8((r4 + 0x17cu), r2);
    _cfg_wr32((r4 + 0x38u), r0);
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr32((r4 + 0x30u), r1);
    r0 = __h18_call_00253aa0(r0, r1, r2, r3);
L_0020cd9c:;
    r3 = _cfg_rd32((r4 + 0x88u));
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x88u), r3);
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r0 = r4;
    r0 = __h18_call_00253ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020cde4; }
L_0020cdd8:;
    r0 = 0x10u;
    r1 = 0x0u;
    goto L_0020a6c0;
L_0020cde4:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020ce10; }
    r1 = 0x270fu;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r0);
    { u32 _a = (r4 + 0x88u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x1u;
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x38u), r2);
    r4 = (r4 + 0x38u);
    _cfg_wr32((r4 + 0x134u), r0);
L_0020ce10:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00208d6c; }
    r4 = 0x0u;
    r6 = r11;
L_0020ce24:;
    r0 = (r4) + ((r4 << 1u));
    r5 = (r7) + ((r0 << 7u));
    { u32 _a = (r5 + 0x34u); u32 _wb = (r5 + 0x34u); r0 = _cfg_rd8(_a); r5 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ce68; }
    r0 = (r5) + (0x20u);
    r3 = (sp) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[3] = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[5] = r2;
    r0 = _cfg_rd32(r6);
    s[4] = r1;
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x3cu), s[0]);
L_0020ce68:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0020ce24; }
    sp = (sp) + (0x84u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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

void Map_Field3DManager(MapFieldWork* work, void* scene_ctx) {
    (void)__h18_lift_00208ce8(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), static_cast<u32>(reinterpret_cast<uintptr_t>(scene_ctx)), 0u, 0u);
}

// DECOMP_FUNC(0x00386184, 5948)
// Exact ARM-state main routine and its seven-word literal pool.  The final
// callback is a separately referenced function at 0x003878c0.
extern "C" u32 __h18_lift_00386184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Engine_TextureStreamer");
extern "C" u32 __h18_lift_00386184(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 320));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    sp = (sp) - (0xbcu);
    r4 = r0;
    r0 = __h18_call_002b4a50(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x310u));
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x4u);
    _cfg_wr32((sp + 0x68u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xcu);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x14u);
    _cfg_wr32((sp + 0x70u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1cu);
    _cfg_wr32((sp + 0x74u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x24u);
    _cfg_wr32((sp + 0x78u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x34u);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x3cu);
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2cu);
    _cfg_wr32((sp + 0x84u), r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x64u), r0);
    if (Z || (N != V)) { goto L_00386768; }
    r0 = (r4) + (0x384u);
    _cfg_wr32((sp + 0x88u), r0);
    r0 = (r4) + (0x38cu);
    _cfg_wr32((sp + 0x8cu), r0);
    r0 = (r4) + (0x394u);
    _cfg_wr32((sp + 0x90u), r0);
    r0 = (r4) + (0x39cu);
    _cfg_wr32((sp + 0x94u), r0);
    r0 = (r4) + (0x3a8u);
    _cfg_wr32((sp + 0x98u), r0);
    r0 = (r4) + (0x3b4u);
    _cfg_wr32((sp + 0x9cu), r0);
    r0 = (r4) + (0x3c0u);
    _cfg_wr32((sp + 0xa0u), r0);
    r0 = (r4) + (0x3ccu);
    _cfg_wr32((sp + 0xa4u), r0);
    r0 = (r4) + (0x3d8u);
    _cfg_wr32((sp + 0xa8u), r0);
    r0 = (r4) + (0x3e4u);
    _cfg_wr32((sp + 0xacu), r0);
    r0 = (r4) + (0x3ecu);
    _cfg_wr32((sp + 0xb0u), r0);
    r0 = (r4) + (0x3f4u);
    _cfg_wr32((sp + 0xb4u), r0);
    r0 = (r4) + (0x3fcu);
    r10 = (sp) + (0x2cu);
    r9 = (sp) + (0x50u);
    _cfg_wr32((sp + 0xb8u), r0);
L_00386278:;
    r1 = _cfg_rd32((sp + 0x64u));
    r0 = _cfg_rd32((r4 + 0x318u));
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 4u));
    _cfg_wr32((sp + 0x28u), r0);
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00386750; }
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (!C || Z) { goto L_00386750; }
L_003862bc:;
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (r6) + ((r8 << 6u));
    r3 = _cfg_rd8s(r0);
    r1 = _cfg_rd32((r1 + 0x4cu));
    (void)_cfg_sub_f(r3, 0x15u, N, Z, C, V);
    r2 = (r1) + ((r8 << 4u));
    r12 = _cfg_rd32(r2);
    _cfg_wr32(sp, r12);
    if (Z) { goto L_00386400; }
    if (!Z && (N == V)) { goto L_00386334; }
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (Z) { goto L_003865d0; }
    if (!Z && (N == V)) { goto L_0038630c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003864b8; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_00386504; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00386744; }
    goto L_00386574;
L_0038630c:;
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    if (Z) { goto L_003864a4; }
    (void)_cfg_sub_f(r3, 0x12u, N, Z, C, V);
    if (Z) { goto L_00386644; }
    (void)_cfg_sub_f(r3, 0x13u, N, Z, C, V);
    if (Z) { r0 = r12; }
    if (Z) { r0 = __h18_call_0038e4c4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00386744;
L_00386334:;
    (void)_cfg_sub_f(r3, 0x1au, N, Z, C, V);
    if (Z) { goto L_00386400; }
    if (!Z && (N == V)) { goto L_0038635c; }
    (void)_cfg_sub_f(r3, 0x17u, N, Z, C, V);
    if (Z) { goto L_00386400; }
    (void)_cfg_sub_f(r3, 0x18u, N, Z, C, V);
    if (Z) { goto L_00386414; }
    (void)_cfg_sub_f(r3, 0x19u, N, Z, C, V);
    if (!Z) { goto L_00386744; }
    goto L_00386370;
L_0038635c:;
    (void)_cfg_sub_f(r3, 0x2bu, N, Z, C, V);
    if (Z) { goto L_003866cc; }
    (void)_cfg_sub_f(r3, 0x2cu, N, Z, C, V);
    if (!Z) { goto L_00386744; }
    goto L_0038671c;
L_00386370:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (!C || Z) { goto L_003863d0; }
L_0038637c:;
    r2 = (r6) + ((r5 << 6u));
    r3 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r3, 0x1au, N, Z, C, V);
    if (!Z) { goto L_003863c4; }
    r2 = _cfg_rd32((r2 + 0x3cu));
    r3 = _cfg_rd32((r0 + 0x3cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003863c4; }
    r2 = 0x4u;
    r2 = (r2) + ((r5 << 4u));
    r2 = _cfg_rd32((r1 + r2));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003863d0; }
    r0 = (r1) + ((r5 << 4u));
    r0 = __h18_call_00234ca8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003863d0;
L_003863c4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!C) { goto L_0038637c; }
L_003863d0:;
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (Z) { goto L_00386744; }
    r1 = _cfg_rd32((sp + 0x28u));
    r2 = 0x4u;
    r2 = (r2) + ((r5 << 4u));
    r1 = _cfg_rd32((r1 + 0x4cu));
    r0 = _cfg_rd32((r1 + r2));
    r1 = (r1) + ((r8 << 4u));
    r0 = __h18_call_003941c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00386744;
L_00386400:;
    r0 = r2;
    r0 = __h18_call_00234ca8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00386744;
L_00386414:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (!C || Z) { goto L_00386474; }
L_00386420:;
    r2 = (r6) + ((r5 << 6u));
    r3 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r3, 0x17u, N, Z, C, V);
    if (!Z) { goto L_00386468; }
    r2 = _cfg_rd32((r2 + 0x3cu));
    r3 = _cfg_rd32((r0 + 0x3cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_00386468; }
    r2 = 0x4u;
    r2 = (r2) + ((r5 << 4u));
    r2 = _cfg_rd32((r1 + r2));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00386474; }
    r0 = (r1) + ((r5 << 4u));
    r0 = __h18_call_00234ca8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00386474;
L_00386468:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!C) { goto L_00386420; }
L_00386474:;
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (Z) { goto L_00386744; }
    r1 = _cfg_rd32((sp + 0x28u));
    r2 = 0x4u;
    r2 = (r2) + ((r5 << 4u));
    r1 = _cfg_rd32((r1 + 0x4cu));
    r0 = _cfg_rd32((r1 + r2));
    r1 = (r1) + ((r8 << 4u));
    r0 = __h18_call_00393838(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00386744;
L_003864a4:;
    r0 = r12;
    r0 = __h18_call_002010e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00386744;
L_003864b8:;
    r1 = 0x0u;
    r0 = r12;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x35cu));
    r1 = (r0) + (r2);
    _cfg_wr32((r4 + 0x35cu), r1);
    r0 = _cfg_rd32(sp);
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x364u));
    r1 = (r0) + (r2);
    _cfg_wr32((r4 + 0x364u), r1);
    goto L_00386744;
L_00386504:;
    r1 = 0x2u;
    r0 = r12;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x36cu));
    r1 = (r0) + (r2);
    _cfg_wr32((r4 + 0x36cu), r1);
    r0 = _cfg_rd32(sp);
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x374u));
    r1 = (r0) + (r2);
    _cfg_wr32((r4 + 0x374u), r1);
    r0 = _cfg_rd32(sp);
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x37cu));
    r1 = (r0) + (r2);
    _cfg_wr32((r4 + 0x37cu), r1);
    goto L_00386744;
L_00386574:;
    r0 = _cfg_rd32((sp + 0x88u));
    r5 = 0x0u;
    r11 = (sp) + (0x58u);
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((sp + 0x8cu));
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = _cfg_rd32((sp + 0x90u));
    _cfg_wr32((sp + 0x60u), r0);
L_00386594:;
    r0 = _cfg_rd32(sp);
    r1 = r5;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r11 + (r5 << 2u)));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (r2);
    _cfg_wr32(r0, r1);
    if (N != V) { goto L_00386594; }
    goto L_00386744;
L_003865d0:;
    s[0] = _cfg_rd32((sp + 0x94u));
    r5 = 0x0u;
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = _cfg_rd32((sp + 0x98u));
    r11 = (sp) + (0x8u);
    _cfg_wr32((sp + 0xcu), s[0]);
    s[0] = _cfg_rd32((sp + 0x9cu));
    _cfg_wr32((sp + 0x10u), s[0]);
    s[0] = _cfg_rd32((sp + 0xa0u));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[0] = _cfg_rd32((sp + 0xa4u));
    _cfg_wr32((sp + 0x18u), s[0]);
    r0 = _cfg_rd32((sp + 0xa8u));
    _cfg_wr32((sp + 0x1cu), r0);
L_00386608:;
    r0 = _cfg_rd32(sp);
    r1 = r5;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r11 + (r5 << 2u)));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (r2);
    _cfg_wr32(r0, r1);
    if (N != V) { goto L_00386608; }
    goto L_00386744;
L_00386644:;
    s[0] = _cfg_rd32((sp + 0xacu));
    r5 = 0x0u;
    _cfg_wr32((sp + 0x2cu), s[0]);
    s[0] = _cfg_rd32((sp + 0xb0u));
    _cfg_wr32((sp + 0x30u), s[0]);
    s[0] = _cfg_rd32((sp + 0xb4u));
    _cfg_wr32((sp + 0x34u), s[0]);
    s[0] = _cfg_rd32((sp + 0xb8u));
    _cfg_wr32((sp + 0x38u), s[0]);
    r0 = _cfg_rd32((sp + 0x68u));
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = _cfg_rd32((sp + 0x6cu));
    _cfg_wr32((sp + 0x40u), r0);
    r0 = _cfg_rd32((sp + 0x70u));
    _cfg_wr32((sp + 0x44u), r0);
    r0 = _cfg_rd32((sp + 0x74u));
    _cfg_wr32((sp + 0x48u), r0);
    r0 = _cfg_rd32((sp + 0x78u));
    _cfg_wr32((sp + 0x4cu), r0);
L_00386690:;
    r0 = _cfg_rd32(sp);
    r1 = r5;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r10 + (r5 << 2u)));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (r2);
    _cfg_wr32(r0, r1);
    if (N != V) { goto L_00386690; }
    goto L_00386744;
L_003866cc:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r5 = 0x0u;
    _cfg_wr32((sp + 0x50u), r0);
    r0 = _cfg_rd32((sp + 0x80u));
    _cfg_wr32((sp + 0x54u), r0);
L_003866e0:;
    r0 = _cfg_rd32(sp);
    r1 = r5;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r9 + (r5 << 2u)));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (r2);
    _cfg_wr32(r0, r1);
    if (N != V) { goto L_003866e0; }
    goto L_00386744;
L_0038671c:;
    r1 = 0x0u;
    r0 = r12;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x42cu));
    r1 = (r0) + (r2);
    r0 = _cfg_rd32((sp + 0x84u));
    _cfg_wr32(r0, r1);
L_00386744:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    if (!C) { goto L_003862bc; }
L_00386750:;
    r1 = _cfg_rd32((sp + 0x64u));
    r0 = _cfg_rd32((r4 + 0x310u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x64u), r1);
    if (!Z && (N == V)) { goto L_00386278; }
L_00386768:;
    r0 = _cfg_rd32((r4 + 0x35cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386784; }
    r2 = 0x94u;
    r0 = (r0) * (r2);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x360u), r0);
L_00386784:;
    r0 = _cfg_rd32((r4 + 0x364u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003867a0; }
    r2 = 0xa8u;
    r0 = (r0) * (r2);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x368u), r0);
L_003867a0:;
    r0 = _cfg_rd32((r4 + 0x36cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003867b8; }
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x370u), r0);
L_003867b8:;
    r0 = _cfg_rd32((r4 + 0x374u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003867d4; }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r0 << 3u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x378u), r0);
L_003867d4:;
    r0 = _cfg_rd32((r4 + 0x37cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003867f0; }
    r0 = (r0) + ((r0 << 4u));
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x380u), r0);
L_003867f0:;
    r0 = _cfg_rd32((r4 + 0x384u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038680c; }
    r2 = 0x1b4u;
    r0 = (r0) * (r2);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x388u), r0);
L_0038680c:;
    r0 = _cfg_rd32((r4 + 0x38cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386828; }
    r2 = 0x54u;
    r0 = (r0) * (r2);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x390u), r0);
L_00386828:;
    r0 = _cfg_rd32((r4 + 0x394u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386840; }
    r0 = (r0 << 4u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x398u), r0);
L_00386840:;
    r0 = _cfg_rd32((r4 + 0x3e4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386858; }
    r0 = (r0 << 5u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3e8u), r0);
L_00386858:;
    r0 = _cfg_rd32((r4 + 0x3ecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386874; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3f0u), r0);
L_00386874:;
    r0 = _cfg_rd32((r4 + 0x3f4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038688c; }
    r0 = (r0 << 5u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3f8u), r0);
L_0038688c:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003868a8; }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x400u), r0);
L_003868a8:;
    r0 = _cfg_rd32((r4 + 0x404u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003868c4; }
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x408u), r0);
L_003868c4:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003868e0; }
    r2 = 0x2cu;
    r0 = (r0) * (r2);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x410u), r0);
L_003868e0:;
    r0 = _cfg_rd32((r4 + 0x414u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003868fc; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x418u), r0);
L_003868fc:;
    r0 = _cfg_rd32((r4 + 0x41cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386918; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x420u), r0);
L_00386918:;
    r0 = _cfg_rd32((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386934; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 3u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x428u), r0);
L_00386934:;
    r0 = _cfg_rd32((r4 + 0x42cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386950; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 3u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x430u), r0);
L_00386950:;
    r0 = _cfg_rd32((r4 + 0x434u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038696c; }
    r2 = 0x68u;
    r0 = (r0) * (r2);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x438u), r0);
L_0038696c:;
    r0 = _cfg_rd32((r4 + 0x43cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386988; }
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x440u), r0);
L_00386988:;
    r0 = _cfg_rd32((r4 + 0x39cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003869bc; }
    r1 = 0x58u;
    r0 = (r0) * (r1);
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3a0u), r0);
    r0 = _cfg_rd32((r4 + 0x39cu));
    r1 = r5;
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3a4u), r0);
L_003869bc:;
    r0 = _cfg_rd32((r4 + 0x3a8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003869ec; }
    r0 = (r0 << 7u);
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3acu), r0);
    r0 = _cfg_rd32((r4 + 0x3a8u));
    r1 = r5;
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3b0u), r0);
L_003869ec:;
    r0 = _cfg_rd32((r4 + 0x3b4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386a20; }
    r1 = 0xa8u;
    r0 = (r0) * (r1);
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3b8u), r0);
    r0 = _cfg_rd32((r4 + 0x3b4u));
    r1 = r5;
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3bcu), r0);
L_00386a20:;
    r0 = _cfg_rd32((r4 + 0x3c0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386a54; }
    r0 = ((r0 << 4u)) - (r0);
    r1 = r5;
    r0 = (r0 << 2u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3c4u), r0);
    r0 = _cfg_rd32((r4 + 0x3c0u));
    r1 = r5;
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3c8u), r0);
L_00386a54:;
    r0 = _cfg_rd32((r4 + 0x3ccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386a88; }
    r0 = (r0) + ((r0 << 1u));
    r1 = r5;
    r0 = (r0 << 4u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3d0u), r0);
    r0 = _cfg_rd32((r4 + 0x3ccu));
    r1 = r5;
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3d4u), r0);
L_00386a88:;
    r0 = _cfg_rd32((r4 + 0x3d8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386abc; }
    r1 = 0x2cu;
    r0 = (r0) * (r1);
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3dcu), r0);
    r0 = _cfg_rd32((r4 + 0x3d8u));
    r1 = r5;
    r0 = (r0 << 1u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3e0u), r0);
L_00386abc:;
    r11 = 0x0u;
    r1 = (sp) + (0x44u);
    r0 = r11;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r11);
    _cfg_wr32((sp + 0x20u), r11);
    _cfg_wr32((sp + 0x68u), r11);
    _cfg_wr32((sp + 0x28u), r11);
    _cfg_wr32((sp + 0x18u), r11);
    _cfg_wr32((sp + 0x4cu), r11);
    _cfg_wr32((sp + 0x3cu), r11);
    _cfg_wr32((sp + 0xcu), r11);
    _cfg_wr32((sp + 0x8u), r11);
    _cfg_wr32((sp + 0x54u), r11);
    _cfg_wr32((sp + 0x38u), r11);
    _cfg_wr32((sp + 0x5cu), r11);
    _cfg_wr32((sp + 0x78u), r0);
    _cfg_wr32((sp + 0x58u), r11);
    _cfg_wr32((sp + 0x40u), r11);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x60u), r11);
    _cfg_wr32((sp + 0x64u), r0);
    _cfg_wr32((sp + 0x74u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x7cu), r0);
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = _cfg_rd32((r4 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x94u), r0);
    if (Z || (N != V)) { goto L_003877a4; }
L_00386b40:;
    r1 = _cfg_rd32((sp + 0x94u));
    r0 = _cfg_rd32((r4 + 0x318u));
    r1 = (r1) + ((r1 << 2u));
    r7 = (r0) + ((r1 << 4u));
    r0 = r7;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038778c; }
    r0 = r7;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x84u), r0);
    r0 = r7;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r0 = _cfg_rd32((sp + 0x94u)); }
    r6 = 0x0u;
    if (C && !Z) { r5 = ((r0) & 0xFFFFu); }
    if (!C || Z) { goto L_0038778c; }
L_00386b8c:;
    r1 = _cfg_rd32((sp + 0x84u));
    r0 = _cfg_rd32((r7 + 0x4cu));
    r1 = (r1) + ((r6 << 6u));
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r1 = _cfg_rd8s(r1);
    _cfg_wr32((sp + 0x90u), r0);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_00386ea8; }
    if (N == V) { goto L_00386bcc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00386be8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00386ca0; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00387780; }
    goto L_00386da0;
L_00386bcc:;
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (Z) { goto L_0038736c; }
    (void)_cfg_sub_f(r1, 0x2bu, N, Z, C, V);
    if (Z) { goto L_00387678; }
    (void)_cfg_sub_f(r1, 0x2cu, N, Z, C, V);
    if (!Z) { goto L_00387780; }
    goto L_0038772c;
L_00386be8:;
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00386c40; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x44u));
    r3 = _cfg_rd32((r4 + 0x360u));
    r2 = 0x94u;
    r12 = (r0) + ((r0 << 2u));
    r0 = (r12) + ((r0 << 5u));
    r2 = (r9) * (r2);
    r0 = (r3) + ((r0 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x44u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x44u), r0);
L_00386c40:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x28u));
    r3 = 0xa8u;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x368u));
    r12 = ((r2 << 3u)) - (r2);
    r2 = (r9) * (r3);
    r3 = (r12) + ((r12 << 1u));
    r0 = (r0) + ((r3 << 3u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x28u), r0);
    goto L_00387780;
L_00386ca0:;
    r1 = 0x2u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00386cec; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x4cu));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x370u));
    r2 = (r9 << 2u);
    r0 = (r0) + ((r3 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4cu));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x4cu), r0);
L_00386cec:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00386d44; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x70u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x378u));
    r3 = (r2) + ((r2 << 2u));
    r2 = (r9) + ((r9 << 2u));
    r0 = (r0) + ((r3 << 3u));
    r2 = (r2 << 3u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x70u), r0);
L_00386d44:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x74u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x380u));
    r3 = (r2) + ((r2 << 4u));
    r2 = (r9) + ((r9 << 4u));
    r0 = (r0) + ((r3 << 1u));
    r2 = (r2 << 1u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x74u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x74u), r0);
    goto L_00387780;
L_00386da0:;
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00386df8; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x78u));
    r12 = 0x6du;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x388u));
    r12 = (r2) * (r12);
    r3 = 0x1b4u;
    r2 = (r9) * (r3);
    r0 = (r0) + ((r12 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x78u), r0);
L_00386df8:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00386e54; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x34u));
    r3 = 0x54u;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x390u));
    r12 = ((r2 << 3u)) - (r2);
    r2 = (r9) * (r3);
    r3 = (r12) + ((r12 << 1u));
    r0 = (r0) + ((r3 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x34u), r0);
L_00386e54:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x2u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x64u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x398u));
    r2 = (r9 << 4u);
    r0 = (r0) + ((r3 << 4u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x64u), r0);
    goto L_00387780;
L_00386ea8:;
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00386f74; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r12 = _cfg_rd32((sp + 0x48u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3a0u));
    r2 = 0x58u;
    r3 = (r12) + ((r12 << 1u));
    r3 = (r3) + ((r12 << 3u));
    r2 = (r9) * (r2);
    r0 = (r0) + ((r3 << 3u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x48u));
    lr = (r0) + (r9);
    (void)_cfg_sub_f(lr, r0, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!C) { r1 = 0x0u; }
    if (Z) { goto L_00386f70; }
    if (!C || Z) { goto L_00386f30; }
    r1 = (lr) - (r0);
    r1 = (r1) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00386f30; }
    r3 = _cfg_rd32((r4 + 0x3a4u));
    r2 = 0x1u;
    r3 = (r3) + ((r0 << 1u));
    _cfg_wr16(r3, r5);
L_00386f30:;
    r3 = (lr) - (r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00386f70; }
L_00386f3c:;
    r12 = _cfg_rd32((r4 + 0x3a4u));
    r9 = (r0) + (r2);
    r2 = (r2) + (0x1u);
    r12 = (r12) + ((r9 << 1u));
    r10 = (r0) + (r2);
    _cfg_wr16(r12, r5);
    r12 = _cfg_rd32((r4 + 0x3a4u));
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    r12 = (r12) + ((r10 << 1u));
    r2 = (r2) + (0x1u);
    _cfg_wr16(r12, r5);
    if (C && !Z) { goto L_00386f3c; }
L_00386f70:;
    _cfg_wr32((sp + 0x48u), lr);
L_00386f74:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387038; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x8u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3acu));
    r2 = (r9 << 7u);
    r0 = (r0) + ((r3 << 7u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    lr = (r0) + (r9);
    (void)_cfg_sub_f(lr, r0, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!C) { r1 = 0x0u; }
    if (Z) { goto L_00387034; }
    if (!C || Z) { goto L_00386ff4; }
    r1 = (lr) - (r0);
    r1 = (r1) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00386ff4; }
    r3 = _cfg_rd32((r4 + 0x3b0u));
    r2 = 0x1u;
    r3 = (r3) + ((r0 << 1u));
    _cfg_wr16(r3, r5);
L_00386ff4:;
    r3 = (lr) - (r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00387034; }
L_00387000:;
    r12 = _cfg_rd32((r4 + 0x3b0u));
    r9 = (r0) + (r2);
    r2 = (r2) + (0x1u);
    r12 = (r12) + ((r9 << 1u));
    r10 = (r0) + (r2);
    _cfg_wr16(r12, r5);
    r12 = _cfg_rd32((r4 + 0x3b0u));
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    r12 = (r12) + ((r10 << 1u));
    r2 = (r2) + (0x1u);
    _cfg_wr16(r12, r5);
    if (C && !Z) { goto L_00387000; }
L_00387034:;
    _cfg_wr32((sp + 0x8u), lr);
L_00387038:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x2u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387108; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x20u));
    r3 = _cfg_rd32((r4 + 0x3b8u));
    r2 = 0xa8u;
    r0 = ((r0 << 3u)) - (r0);
    r2 = (r9) * (r2);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r3) + ((r0 << 3u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    lr = (r0) + (r9);
    (void)_cfg_sub_f(lr, r0, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!C) { r1 = 0x0u; }
    if (Z) { goto L_00387104; }
    if (!C || Z) { goto L_003870c4; }
    r1 = (lr) - (r0);
    r1 = (r1) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003870c4; }
    r3 = _cfg_rd32((r4 + 0x3bcu));
    r2 = 0x1u;
    r3 = (r3) + ((r0 << 1u));
    _cfg_wr16(r3, r5);
L_003870c4:;
    r3 = (lr) - (r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00387104; }
L_003870d0:;
    r12 = _cfg_rd32((r4 + 0x3bcu));
    r9 = (r0) + (r2);
    r2 = (r2) + (0x1u);
    r12 = (r12) + ((r9 << 1u));
    r10 = (r0) + (r2);
    _cfg_wr16(r12, r5);
    r12 = _cfg_rd32((r4 + 0x3bcu));
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    r12 = (r12) + ((r10 << 1u));
    r2 = (r2) + (0x1u);
    _cfg_wr16(r12, r5);
    if (C && !Z) { goto L_003870d0; }
L_00387104:;
    _cfg_wr32((sp + 0x20u), lr);
L_00387108:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x3u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_003871cc; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3c4u));
    r2 = ((r9 << 4u)) - (r9);
    r3 = ((r11 << 4u)) - (r11);
    r2 = (r2 << 2u);
    r0 = (r0) + ((r3 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r10 = (r11) + (r9);
    (void)_cfg_sub_f(r10, r11, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!C) { r0 = 0x0u; }
    if (Z) { goto L_003871c8; }
    if (!C || Z) { goto L_00387188; }
    r0 = (r10) - (r11);
    r0 = (r0) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00387188; }
    r2 = _cfg_rd32((r4 + 0x3c8u));
    r1 = 0x1u;
    r2 = (r2) + ((r11 << 1u));
    _cfg_wr16(r2, r5);
L_00387188:;
    r2 = (r10) - (r11);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!C || Z) { goto L_003871c8; }
L_00387194:;
    r3 = _cfg_rd32((r4 + 0x3c8u));
    r12 = (r11) + (r1);
    r1 = (r1) + (0x1u);
    r3 = (r3) + ((r12 << 1u));
    r9 = (r11) + (r1);
    _cfg_wr16(r3, r5);
    r3 = _cfg_rd32((r4 + 0x3c8u));
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    r3 = (r3) + ((r9 << 1u));
    r1 = (r1) + (0x1u);
    _cfg_wr16(r3, r5);
    if (C && !Z) { goto L_00387194; }
L_003871c8:;
    r11 = r10;
L_003871cc:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x4u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387298; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x68u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3d0u));
    r2 = (r9) + ((r9 << 1u));
    r3 = (r3) + ((r3 << 1u));
    r2 = (r2 << 4u);
    r0 = (r0) + ((r3 << 4u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x68u));
    lr = (r0) + (r9);
    (void)_cfg_sub_f(lr, r0, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!C) { r1 = 0x0u; }
    if (Z) { goto L_00387294; }
    if (!C || Z) { goto L_00387254; }
    r1 = (lr) - (r0);
    r1 = (r1) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00387254; }
    r3 = _cfg_rd32((r4 + 0x3d4u));
    r2 = 0x1u;
    r3 = (r3) + ((r0 << 1u));
    _cfg_wr16(r3, r5);
L_00387254:;
    r3 = (lr) - (r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00387294; }
L_00387260:;
    r12 = _cfg_rd32((r4 + 0x3d4u));
    r9 = (r0) + (r2);
    r2 = (r2) + (0x1u);
    r12 = (r12) + ((r9 << 1u));
    r10 = (r0) + (r2);
    _cfg_wr16(r12, r5);
    r12 = _cfg_rd32((r4 + 0x3d4u));
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    r12 = (r12) + ((r10 << 1u));
    r2 = (r2) + (0x1u);
    _cfg_wr16(r12, r5);
    if (C && !Z) { goto L_00387260; }
L_00387294:;
    _cfg_wr32((sp + 0x68u), lr);
L_00387298:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x5u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r12 = _cfg_rd32((sp + 0x18u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3dcu));
    r2 = 0x2cu;
    r3 = (r12) + ((r12 << 1u));
    r3 = (r3) + ((r12 << 3u));
    r2 = (r9) * (r2);
    r0 = (r0) + ((r3 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    lr = (r0) + (r9);
    (void)_cfg_sub_f(lr, r0, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!C) { r1 = 0x0u; }
    if (Z) { goto L_00387364; }
    if (!C || Z) { goto L_00387324; }
    r1 = (lr) - (r0);
    r1 = (r1) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00387324; }
    r3 = _cfg_rd32((r4 + 0x3e0u));
    r2 = 0x1u;
    r3 = (r3) + ((r0 << 1u));
    _cfg_wr16(r3, r5);
L_00387324:;
    r3 = (lr) - (r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00387364; }
L_00387330:;
    r12 = _cfg_rd32((r4 + 0x3e0u));
    r9 = (r0) + (r2);
    r2 = (r2) + (0x1u);
    r12 = (r12) + ((r9 << 1u));
    r10 = (r0) + (r2);
    _cfg_wr16(r12, r5);
    r12 = _cfg_rd32((r4 + 0x3e0u));
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    r12 = (r12) + ((r10 << 1u));
    r2 = (r2) + (0x1u);
    _cfg_wr16(r12, r5);
    if (C && !Z) { goto L_00387330; }
L_00387364:;
    _cfg_wr32((sp + 0x18u), lr);
    goto L_00387780;
L_0038736c:;
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_003873b8; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x4u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3e8u));
    r2 = (r9 << 5u);
    r0 = (r0) + ((r3 << 5u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x4u), r0);
L_003873b8:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387410; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x54u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3f0u));
    r3 = (r2) + ((r2 << 1u));
    r2 = (r9) + ((r9 << 1u));
    r0 = (r0) + ((r3 << 2u));
    r2 = (r2 << 2u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x54u), r0);
L_00387410:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x2u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387460; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x38u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x3f8u));
    r2 = (r9 << 5u);
    r0 = (r0) + ((r3 << 5u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x38u), r0);
L_00387460:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x3u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_003874b8; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x3cu));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x400u));
    r3 = (r2) + ((r2 << 2u));
    r2 = (r9) + ((r9 << 2u));
    r0 = (r0) + ((r3 << 2u));
    r2 = (r2 << 2u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x3cu), r0);
L_003874b8:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x4u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387510; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x58u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x408u));
    r3 = ((r2 << 3u)) - (r2);
    r2 = ((r9 << 3u)) - (r9);
    r0 = (r0) + ((r3 << 2u));
    r2 = (r2 << 2u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x58u), r0);
L_00387510:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x5u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038756c; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = _cfg_rd32((r4 + 0x410u));
    r2 = 0x2cu;
    r12 = (r0) + ((r0 << 1u));
    r0 = (r12) + ((r0 << 3u));
    r2 = (r9) * (r2);
    r0 = (r3) + ((r0 << 2u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0xcu), r0);
L_0038756c:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x6u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_003875c4; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x5cu));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x418u));
    r3 = (r2) + ((r2 << 1u));
    r2 = (r9) + ((r9 << 1u));
    r0 = (r0) + ((r3 << 2u));
    r2 = (r2 << 2u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x5cu));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x5cu), r0);
L_003875c4:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x7u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038761c; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x40u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x420u));
    r3 = (r2) + ((r2 << 1u));
    r2 = (r9) + ((r9 << 1u));
    r0 = (r0) + ((r3 << 2u));
    r2 = (r2 << 2u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x40u), r0);
L_0038761c:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x8u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x60u));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x428u));
    r3 = (r2) + ((r2 << 1u));
    r2 = (r9) + ((r9 << 1u));
    r0 = (r0) + ((r3 << 3u));
    r2 = (r2 << 3u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x60u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x60u), r0);
    goto L_00387780;
L_00387678:;
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_003876d0; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x50u));
    r3 = _cfg_rd32((r4 + 0x438u));
    r2 = 0x68u;
    r12 = (r0) + ((r0 << 2u));
    r0 = (r12) + ((r0 << 3u));
    r2 = (r9) * (r2);
    r0 = (r3) + ((r0 << 3u));
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x50u));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x50u), r0);
L_003876d0:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x6cu));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x440u));
    r3 = ((r2 << 4u)) - (r2);
    r2 = ((r9 << 4u)) - (r9);
    r0 = (r0) + ((r3 << 2u));
    r2 = (r2 << 2u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x6cu), r0);
    goto L_00387780;
L_0038772c:;
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_00387780; }
    r0 = r10;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x7cu));
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x430u));
    r3 = (r2) + ((r2 << 1u));
    r2 = (r9) + ((r9 << 1u));
    r0 = (r0) + ((r3 << 3u));
    r2 = (r2 << 3u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + (r9);
    _cfg_wr32((sp + 0x7cu), r0);
L_00387780:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_00386b8c; }
L_0038778c:;
    r1 = _cfg_rd32((sp + 0x94u));
    r0 = _cfg_rd32((r4 + 0x310u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x94u), r1);
    if (!Z && (N == V)) { goto L_00386b40; }
L_003877a4:;
    r1 = _cfg_rd32((r4 + 0x384u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003877c0; }
    r3 = 0x385d84u;
    r0 = _cfg_rd32((r4 + 0x388u));
    r2 = 0x1b4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_003877c0:;
    r1 = _cfg_rd32((r4 + 0x35cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003877dc; }
    r3 = 0x3878c0u;
    r0 = _cfg_rd32((r4 + 0x360u));
    r2 = 0x94u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_003877dc:;
    r1 = _cfg_rd32((r4 + 0x364u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003877f8; }
    r3 = 0x385d74u;
    r0 = _cfg_rd32((r4 + 0x368u));
    r2 = 0xa8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_003877f8:;
    r1 = _cfg_rd32((r4 + 0x374u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00387814; }
    r3 = 0x387e78u;
    r0 = _cfg_rd32((r4 + 0x378u));
    r2 = 0x28u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00387814:;
    r1 = _cfg_rd32((r4 + 0x42cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00387830; }
    r3 = 0x140decu;
    r0 = _cfg_rd32((r4 + 0x430u));
    r2 = 0x18u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00387830:;
    r1 = _cfg_rd32((r4 + 0x434u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038784c; }
    r3 = 0x151a8cu;
    r0 = _cfg_rd32((r4 + 0x438u));
    r2 = 0x68u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_0038784c:;
    r1 = _cfg_rd32((r4 + 0x43cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00387868; }
    r3 = 0x151a7cu;
    r0 = _cfg_rd32((r4 + 0x440u));
    r2 = 0x3cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00387868:;
    r0 = _cfg_rd32((r4 + 0x310u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038789c; }
L_00387878:;
    r0 = _cfg_rd32((r4 + 0x318u));
    r1 = (r5) + ((r5 << 2u));
    r0 = (r0) + ((r1 << 4u));
    r1 = 0x0u;
    r0 = __h18_call_00141080(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x310u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00387878; }
L_0038789c:;
    sp = (sp) + (0xbcu);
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

// DECOMP_FUNC(0x003878c0, 16)
// Comparator callback: load two halfwords, subtract, and return the result.
s32 Engine_TextureStreamer_Compare(const void* lhs, const void* rhs) {
    const u32 left = *static_cast<const volatile u16*>(lhs);
    const u32 right = *static_cast<const volatile u16*>(rhs);
    return static_cast<s32>(left - right);
}

} // namespace smt4::engine
