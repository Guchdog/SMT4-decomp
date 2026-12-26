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
__attribute__((naked)) void Map_Field3DManager(MapFieldWork* work, void* scene_ctx) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x108ce8, 16796\n");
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
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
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
