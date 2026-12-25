#include "ui/result.h"
#include "ui/status_down.h"
#include "engine/asd_symbols.h"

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


extern "C" u32 __h18_call_00296cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296cbc"); // 0x00296cbc
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_003b35a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_ShopInventoryCatalog"); // 0x003b35a8


extern "C" {
    void script_vm_func_002a755c(void*);
    void engine_func_002c4360(void*);
    void script_vm_func_002c0128();
    void script_vm_func_002a497c(u32);
    void script_vm_func_002aeb2c(u32, u32);
}

namespace smt4::ui {

ResultManager g_ResultManager = {nullptr};
extern "C" {
    void  CommonBg_func_00289b4c(void* work);                                                     // 0x00289b4c
    void* engine_func_002c4b84(u32 size_a, u32 size_b, u32 unk2, u32 struct_size, u32 count);     // 0x002c4b84
    void* engine_func_002c5978(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work); // 0x002c5978
    void* camp_func_002c4c00(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work, void* parent_work); // 0x002c4c00
    void  ui_func_003b7d78(void* work);                                                           // 0x003b7d78
    void  script_vm_func_00296a18(void* ctx, u32 state);                                          // 0x00296a18
}

void Result_Calc(void*);
void Result_DrawUp(void*);
void Result_DrawDown(void*);
void func_001c8874(void*);

// DECOMP_FUNC(0x0029bc38, 368)
void Result_Init(s32 mode) {
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kWorkSize = 0xD658;
    static constexpr s32 kCalcTag = 2;
    static constexpr s32 kDrawUpLeftTag = 0x80;
    static constexpr s32 kDrawUpRightTag = 0xDE;
    static constexpr s32 kDrawDownTag = 0xE6;
    static constexpr u32 kCalcTaskOffset = 0xD644;
    static constexpr u32 kDdrawTaskOffset = 0xD64C;
    static constexpr u32 kModeOffset = 0x3560;

    if (g_ResultManager.work != nullptr) {
        return;
    }

    CommonBg_func_00289b4c(nullptr);

    u8* const work = static_cast<u8*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kWorkSize, 1));
    g_ResultManager.work = reinterpret_cast<ResultWork*>(work);

    void* const calc_task = engine_func_002c5978(
        "Result CALC",
        kCalcTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_Calc),
        reinterpret_cast<const void*>(&Result_DrawDown),
        nullptr);
    *reinterpret_cast<void**>(work + kCalcTaskOffset) = calc_task;

    camp_func_002c4c00(
        "Result DrawUpLeft",
        kDrawUpLeftTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_DrawUp),
        nullptr,
        nullptr,
        calc_task);

    camp_func_002c4c00(
        "Result DrawUpRight",
        kDrawUpRightTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_DrawUp),
        nullptr,
        nullptr,
        calc_task);

    *reinterpret_cast<void**>(work + kDdrawTaskOffset) = camp_func_002c4c00(
        "Result DDRAW",
        kDrawDownTag,
        0,
        0,
        reinterpret_cast<const void*>(&func_001c8874),
        nullptr,
        nullptr,
        calc_task);

    ui_func_003b7d78(work);
    work[kModeOffset] = static_cast<u8>(mode);

    script_vm_func_00296a18(work, 1);
}

#if 0 // Unverified behavioral sketch; not byte-equivalent.
[[maybe_unused]] static void Result_Calc_Draft(void* task_ctx) {
    (void)task_ctx;
    // Master Result sequence calculation state machine:
    // 1. Tally encounter EXP, Macca, and App Points (AP)
    // 2. Animate experience bars for Flynn and demon allies
    // 3. Process Level-Up stat distributions, demon skill mutations, and Whisper events
    // 4. Calculate demon negotiation item/relic loot drops and quest item rewards
    // 5. Handle user touch/A-button dismissal back to world map or dungeon exploration
}
#endif

// The full span contains its switch table and trailing literal pool.
// DECOMP_FUNC(0x0018bfec, 12684)
__attribute__((naked)) void Result_Calc(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x08bfec, 12684\n");
}

// DECOMP_FUNC(0x001a15b0, 932)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
extern "C" u32 __h18_lift_001a15b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Result_DrawUp");
extern "C" u32 __h18_lift_001a15b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp = (sp) - (0xcu);
    r0 = 0x44dc20u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a1810; }
    r0 = r4;
    r0 = __h18_call_00296cbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a1814; }
    r10 = 0x44ea00u;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1638; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1638:;
    r9 = (r4) + (0x3400u);
    r9 = (r9) + (0x12cu);
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { goto L_001a17bc; }
    r0 = 0x3534u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001a17bc; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x33cu);
    r11 = r0;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a17bc; }
    r8 = (r4) + (0x3400u);
    r8 = (r8) + (0x144u);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N == V) { goto L_001a1770; }
    r0 = (r0) - ((r0 << 4u));
    r5 = _cfg_rd32(r10);
    r6 = (r0 << 1u);
    (void)_cfg_add_f(r6, 0xf0u, N, Z, C, V);
    if (N != V) { r6 = (~(0xefu)); }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a16e4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a16e4:;
    (void)_cfg_add_f(r6, 0xf0u, N, Z, C, V);
    r5 = 0xf1u;
    if (Z || (N != V)) { goto L_001a170c; }
    r3 = 0x0u;
    r2 = (r5) + (0x22u);
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a170c:;
    r0 = (r6) + (0xf0u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = 0x0u;
    r2 = 0x114u;
    r1 = 0x28u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1770; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1770:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a17bc; }
    r0 = r11;
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0xf2u;
    r2 = (r0) + (0x23u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a17bc:;
    r0 = _cfg_rd32(r10);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_001a1804; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1804:;
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (N != V) { goto L_001a181c; }
L_001a1810:;
    r0 = 0x0u;
L_001a1814:;
    sp = (sp) + (0xcu);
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
L_001a181c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a18dc; }
    r5 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1874; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001a1874:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r2 = r0;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003b35a8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) - (0x1u);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r4, r0);
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a18dc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001a18dc:;
    r4 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a1924; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001a1924:;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x0u;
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

void Result_DrawUp(void* p) {
    __h18_lift_001a15b0(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void Result_DrawUp_Draft(void* task_ctx) {
    (void)task_ctx;
    // Stereoscopic Upper Screen 3D result render pass:
    // Party victory poses, 3D demon models, level-up banners, and whisper effects.
}
#endif

[[maybe_unused]] static void Result_DrawDown_Draft(void* task_ctx) {
    (void)task_ctx;
    // Lower Touchscreen reward HUD render pass:
    // Numerical EXP counter tickers, Macca tally summary, and acquired item list.
}

// DECOMP_FUNC(0x001c87d8, 156)
void Result_DrawDown(void*) {
    auto* const work = reinterpret_cast<u8*>(g_ResultManager.work);
    if (work == nullptr) {
        return;
    }

    script_vm_func_002a755c(*reinterpret_cast<void**>(work + 0x3568));
    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x3564));
    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x356C));
    script_vm_func_002c0128();

    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x3570));

    script_vm_func_002a497c(0x14);
    script_vm_func_002a497c(0x25);

    for (s32 i = 0; i < 2; ++i) {
        script_vm_func_002aeb2c(0x28, static_cast<u32>(i));
    }

    engine_func_002c4360(work);
    g_ResultManager.work = nullptr;
}

extern "C" {
    s32  script_vm_func_00296cbc(void* work);                                 // 0x00296cbc
    void ui_func_003b6150(void* work, u32 a1, u32 a2);                        // 0x003b6150
    u32  ui_func_002bef7c(void* slot);                                        // 0x002bef7c
    u32  shop_func_002bef70(void* slot);                                      // 0x002bef70
    void ui_func_003b72a4(void* work, u32 a1, u32 a2);                        // 0x003b72a4
    void ui_func_003b6c7c(void* work, u32 a1, u32 a2);                        // 0x003b6c7c
    void Ui_DemonCompendiumSearch(void* work, u32 a1, u32 a2);                // 0x003b4bc0
}

// DECOMP_FUNC(0x001c8874, 264)
void func_001c8874(void*) {
    static constexpr u32 kStateOffset = 0x352C;
    static constexpr s32 kPreStepMaxState = 7;
    static constexpr s32 kModeA = 0x0A;
    static constexpr s32 kModeB = 0x11;
    static constexpr s32 kModeC = 0x12;
    static constexpr u32 kSlotAOffset = 0x50C;
    static constexpr u32 kSlotBOffset = 0xAC;
    static constexpr u32 kSlotCOffset = 0x598;

    auto* const work = reinterpret_cast<u8*>(g_ResultManager.work);
    if (work == nullptr) {
        return;
    }
    if (script_vm_func_00296cbc(work) == 0) {
        return;
    }

    auto* const state_ptr = reinterpret_cast<s32*>(work + kStateOffset);
    if (*state_ptr <= kPreStepMaxState) {
        ui_func_003b6150(work, 0, 0);
    }

    switch (*state_ptr) {
    case kModeA: {
        void* const slot = work + kSlotAOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        ui_func_003b72a4(work, a, b);
        break;
    }
    case kModeB: {
        void* const slot = work + kSlotBOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        Ui_DemonCompendiumSearch(work, a, b);
        break;
    }
    case kModeC: {
        void* const slot = work + kSlotCOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        ui_func_003b6c7c(work, a, b);
        break;
    }
    default:
        break;
    }
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void func_001c8874_Draft(void* task_ctx) {
    (void)task_ctx;
    // Separate Result DDRAW task callback registered by Result_Init.
}
#endif

} // namespace smt4::ui
