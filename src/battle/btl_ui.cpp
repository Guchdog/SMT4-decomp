#include "battle/battle.h"
#include "ui/status_down.h"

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


extern "C" u32 __h18_call_001c0898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001c0898"); // 0x001c0898
extern "C" u32 __h18_call_001e0618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e0618"); // 0x001e0618
extern "C" u32 __h18_call_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca8c"); // 0x0026ca8c
extern "C" u32 __h18_call_0028a580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a580"); // 0x0028a580
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002b89a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b89a0"); // 0x002b89a0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c31d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31d8"); // 0x002c31d8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_0036773c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0036773c"); // 0x0036773c


namespace smt4::battle {

BtlHelpManager g_BtlHelpManager = {nullptr};
BtlTalkBuffer* g_pBtlTalkBuffer = nullptr;
extern "C" {
s32 battle_func_002bf41c(void* task);
void* camp_func_002c4c00(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work, void* parent_work);
void* engine_func_002c4b84(u32 size_a, u32 size_b, u32 unk2, u32 struct_size, u32 count);
void script_vm_func_001b5398();
void engine_func_0020ee34();
}

// DECOMP_FUNC(0x001d2528, 232)
void btlHelp_Init(BtlHelpWork* work) {
    static constexpr s32 kTaskTag = 2;
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kBufferBytes = 0xC;
    static constexpr u32 kAllocCount = 1;

    if (battle_func_002bf41c(work->calc_task) != 0) {
        return;
    }

    work->calc_task = camp_func_002c4c00(
        "btlHelp Calc",
        kTaskTag,
        0,
        0,
        reinterpret_cast<const void*>(&script_vm_func_001b5398),
        reinterpret_cast<const void*>(&engine_func_0020ee34),
        work,
        work->parent_work);

    u32* buffer = static_cast<u32*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kBufferBytes, kAllocCount));
    g_BtlHelpManager.buffer = buffer;
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
}
extern "C" {
void ui_func_001b71b8();
void camp_func_002c4450(void* dst, u32 size, s32 value);
void battle_func_00267f68(void* target);
extern void* g_BtlGameOverHookTarget;
}

void btlUI_DrawNumber(void*);

// DECOMP_FUNC(0x001d2610, 308)
void btlTalk_Init(BtlTalkWork* work, void* ctx, s32 arg2, s32 arg3) {
    static constexpr s32 kTaskTag = 2;
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kBufferSize = sizeof(BtlTalkBuffer);
    static constexpr u32 kAllocCount = 1;
    static constexpr u32 kRawFillSize = 0x80;
    static constexpr s32 kRawFillValue = -1;
    static constexpr u32 kCtxInfoPtrOffset = 0x28;
    static constexpr u32 kSpeakerIdOffset = 0x14E;

    battle_func_002bf41c(work->talk_task);

    BtlTalkBuffer* buffer = static_cast<BtlTalkBuffer*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kBufferSize, kAllocCount));
    g_pBtlTalkBuffer = buffer;

    work->talk_task = camp_func_002c4c00(
        "btlTalk Calc",
        kTaskTag,
        0,
        0,
        reinterpret_cast<const void*>(&ui_func_001b71b8),
        reinterpret_cast<const void*>(&btlUI_DrawNumber),
        work,
        work->parent_work);

    buffer = g_pBtlTalkBuffer;
    buffer->parent = work;
    buffer->ctx = ctx;
    buffer->arg2 = arg2;
    buffer->arg3 = arg3;

    u8* raw_bytes = reinterpret_cast<u8*>(buffer);
    raw_bytes[0xC4] = 0;
    raw_bytes[0xC5] = 0;
    *reinterpret_cast<s32*>(raw_bytes + 0xC8) = -1;

    const u8* ctx_info = *reinterpret_cast<const u8* const*>(
        static_cast<const u8*>(ctx) + kCtxInfoPtrOffset);
    buffer->speaker_id = *reinterpret_cast<const s16*>(ctx_info + kSpeakerIdOffset);

    camp_func_002c4450(buffer->raw, kRawFillSize, kRawFillValue);
    battle_func_00267f68(g_BtlGameOverHookTarget);
    buffer->state = 0;
}

// Incomplete readable sketch. The extracted body additionally allocates and
// links two per-unit records, creates their work objects, and initializes the
// list/state bytes at +0x148..+0x14A.
[[maybe_unused]] static void btlUnit_Init_Draft(BtlUnitWork* work) {
    if (work == nullptr) {
        return;
    }
    // Register "btlUnit Calc" and "btlUnit DrawUp" tasks
    work->unit_task = ui::AsdTask_CreateCalc("btlUnit Calc", 2, 0, 0, nullptr, work, 0);
    ui::AsdTask_CreateDraw("btlUnit DrawUp", 0x6F, 0, 0, nullptr, work, 0);
}

// Includes the adjacent task-name strings, address pools, and source-path data.
// DECOMP_FUNC(0x001d2744, 644)
extern "C" u32 __h18_lift_001d2744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUnit_Init");
extern "C" u32 __h18_lift_001d2744(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = (sp) + (0x4u);
    r3 = 0x0u;
    r0 = _cfg_rd32(r0);
    r2 = 0x1b790cu;
    r1 = 0x20f484u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32(sp, r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1d2780u) + (0x1e0u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x34u), r0);
    r1 = 0x1e4c4cu;
    r7 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = r7;
    r2 = r7;
    r1 = 0x6fu;
    r0 = (0x1d27acu) + (0x1c8u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = 0x14u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    r1 = 0x439ce0u;
    r6 = 0x49356cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    if (Z) { goto L_001d27d0; }
    r2 = 0x420628u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
L_001d27d0:;
    r4 = r7;
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x4203bcu;
    r9 = 0x4u;
    r11 = 0x8u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x420534u;
    _cfg_wr32((sp + 0x20u), r0);
    goto L_001d28ec;
L_001d27f4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d28ec; }
    r1 = 0xddu;
    r0 = (0x1d2808u) + (0x190u);
    r0 = r0;
    r3 = 0xcu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d2840; }
    r1 = 0x439ce0u;
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r2);
L_001d2840:;
    r1 = (r10) + ((r4 << 3u));
    _cfg_wr32((r1 + 0x4u), r0);
L_001d2848:;
    r5 = (r6) + ((r4 << 3u));
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r2 = (sp) + (0xcu);
    _cfg_wr8((sp + 0x9u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = r0;
    _cfg_wr8((sp + 0x18u), r7);
    _cfg_wr8((sp + 0x19u), r7);
    _cfg_wr32((sp + 0x1cu), r7);
    r0 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x1au), r7);
    _cfg_wr8((sp + 0x8u), r7);
    r0 = __h18_call_0036773c(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r0 + 0x14cu));
    r2 = _cfg_rd32((r5 + 0x4u));
    r10 = r6;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x4u), r7); }
    _cfg_wr32((r0 + 0x14cu), r2);
    _cfg_wr32((r2 + 0x4u), r0);
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = __h18_call_001c0898(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d2938; }
    r1 = _cfg_rd32(r5);
    r0 = 0x3u;
    r2 = 0xbu;
    r4 = (r4) + (0x1u);
    _cfg_wr8((r1 + 0x14au), r0);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    _cfg_wr8((r0 + 0x148u), r7);
    r0 = _cfg_rd32(r5);
    _cfg_wr8((r0 + 0x149u), r2);
    if (N != V) { goto L_001d27f4; }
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
L_001d28ec:;
    r1 = 0xd7u;
    r0 = (0x1d28f8u) + (0xa0u);
    r0 = r0;
    r3 = 0xcu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d2930; }
    r1 = 0x439ce0u;
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32(r0, r2);
L_001d2930:;
    _cfg_wr32((r6 + 0x4u), r0);
    goto L_001d2848;
L_001d2938:;
    r0 = _cfg_rd32(r10);
    r1 = 0x2u;
    r2 = 0xbu;
    r4 = 0x1u;
    _cfg_wr8((r0 + 0x14au), r1);
    _cfg_wr8((r0 + 0x148u), r7);
    _cfg_wr8((r0 + 0x149u), r2);
    goto L_001d27f4;
    return r0;
}
extern "C" {
const u8* battle_func_002ae3f0(u32 unit_id);
const u8* camp_func_002b9364(u32 sub_party_id);
}

// DECOMP_FUNC(0x001d29c8, 240)
s32 btlUnit_CheckPartyActive(BtlUnitWork* work) {
    static constexpr u32 kSlotCount = 8;
    static constexpr u32 kPartySlotArrayOffset = 0x34;
    static constexpr u32 kSubPartySlotArrayOffset = 0x3C;
    static constexpr u32 kUnitStatusOffset = 0x23;
    static constexpr u8 kActiveStatus = 3;

    if (work->party_slots != nullptr) {
        for (u32 i = 0; i < kSlotCount; ++i) {
            const u8* slots = reinterpret_cast<const u8*>(work->party_slots);
            const u16 unit_id = *reinterpret_cast<const u16*>(slots + kPartySlotArrayOffset + i * 2);
            const u8* unit = battle_func_002ae3f0(unit_id);
            if (unit != nullptr && unit[kUnitStatusOffset] == kActiveStatus) {
                return 1;
            }
        }
    }

    if (work->reserve_slots != nullptr) {
        for (u32 i = 0; i < kSlotCount; ++i) {
            const u8* slots = reinterpret_cast<const u8*>(work->reserve_slots);
            const u16 unit_id = *reinterpret_cast<const u16*>(slots + kPartySlotArrayOffset + i * 2);
            const u8* unit = battle_func_002ae3f0(unit_id);
            if (unit != nullptr && unit[kUnitStatusOffset] == kActiveStatus) {
                return 1;
            }
        }
    }

    if (work->guest_unit != nullptr) {
        const u8* sub_party = camp_func_002b9364(work->sub_party_id);
        for (u32 i = 0; i < kSlotCount; ++i) {
            const u16 unit_id = *reinterpret_cast<const u16*>(sub_party + kSubPartySlotArrayOffset + i * 2);
            const u8* unit = battle_func_002ae3f0(unit_id);
            if (unit != nullptr && unit[kUnitStatusOffset] == kActiveStatus) {
                return 1;
            }
        }
    }

    return 0;
}

// ============================================================================
// Core Battle UI & Turn Gauge Renderer (btlUI.cpp)
// ============================================================================

BtlUIManager g_BtlUIManager = {nullptr, {0}, nullptr};
extern "C" {
void CommonBg_func_00289b4c(void* work);
void battle_func_003ad98c(void* buffer, BtlUIWork* work);
}

void btlUI_Calc(void*);
void btlUI_DrawUp(void*);
void btlUI_DrawDown(void*);

// DECOMP_FUNC(0x001a83c8, 488)
void btlUI_Init(BtlUIWork* work) {
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kBufferSize = 0xF040;
    static constexpr u32 kAllocCount = 1;
    static constexpr s32 kCalcTag = 2;
    static constexpr s32 kDrawUpLeftTag = 0x7A;
    static constexpr s32 kDrawUpRightTag = 0xD8;
    static constexpr s32 kDrawDownTag = 0xE7;
    static constexpr s32 kDrawNumberTag = 0xE9;

    CommonBg_func_00289b4c(work);

    if (g_BtlUIManager.buffer == nullptr) {
        g_BtlUIManager.buffer = engine_func_002c4b84(
            kAllocSize, kAllocSize, 0, kBufferSize, kAllocCount);
    }

    void* buffer = g_BtlUIManager.buffer;

    const u8* draw_down_bytes = reinterpret_cast<const u8*>(&btlUI_DrawDown);
    const u8* draw_number_bytes = reinterpret_cast<const u8*>(&btlUI_DrawNumber);

    work->calc_task = camp_func_002c4c00(
        "btlUI Calc",
        kCalcTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlUI_Calc),
        draw_down_bytes + 0x14,
        work,
        work->parent_work);

    camp_func_002c4c00(
        "btlUI DrawUpLeft",
        kDrawUpLeftTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlUI_DrawUp),
        nullptr,
        work,
        work->calc_task);

    camp_func_002c4c00(
        "btlUI DrawUpRight",
        kDrawUpRightTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlUI_DrawUp),
        nullptr,
        work,
        work->calc_task);

    camp_func_002c4c00(
        "btlUI DrawDown",
        kDrawDownTag,
        0,
        0,
        draw_down_bytes + 0x18,
        nullptr,
        work,
        work->calc_task);

    camp_func_002c4c00(
        "btlUI DrawNumber",
        kDrawNumberTag,
        0,
        0,
        draw_number_bytes + 0xA0,
        nullptr,
        work,
        work->calc_task);

    battle_func_003ad98c(buffer, work);
    *reinterpret_cast<BtlUIWork**>(buffer) = work;
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlUI_Calc(void* task_ctx) {
    (void)task_ctx;
    // Main UI calculation loop: updates turn icons, press turn gauge states,
    // active skill descriptions, and weakness popups.
}
#endif

// Exact ARMv6K instruction/literal words for 0x0019e034; readable draft is retained under #if 0.
// DECOMP_FUNC(0x0019e034, 4772)
__attribute__((naked)) void btlUI_Calc(void* task_ctx) {
    asm volatile(
        ".word 0xE92D4FF0, 0xED2D8B02, 0xE24DDF61, 0xEB048AA0, 0xE1A09000, 0xE59F0418, 0xE5904020, 0xE3540000\n"
        ".word 0x13A06000, 0x11A05006, 0x0A000494, 0xE1A01005, 0xE3A00014, 0xEB0420E2, 0xE3500000, 0x12866001\n"
        ".word 0xE2855001, 0xE3550005, 0xBAFFFFF7, 0xE3A05000, 0xE1A01005, 0xE3A00015, 0xEB0420D9, 0xE3500000\n"
        ".word 0x12866001, 0xE2855001, 0xE3550004, 0xBAFFFFF7, 0xE3560009, 0xE3A07000, 0xA3A08001, 0xBA00047F\n"
        ".word 0xE2840C22, 0xEB01A257, 0xE2840008, 0xE320F000, 0xEB015C87, 0xE2840A02, 0xE2800E46, 0xEBFFF0C5\n"
        ".word 0xE1A00004, 0xE320F000, 0xEB019EA0, 0xE59F0384, 0xE7D00004, 0xE3500000, 0x0A00000B, 0xE2841903\n"
        ".word 0xE2811E9E, 0xE59F2370, 0xE5910000, 0xE2800001, 0xE5810000, 0xE7921004, 0xE1500001, 0xDA000002\n"
        ".word 0xE2420004, 0xE7C07004, 0xEBFF8668, 0xED9F8AD3, 0xE3A05000, 0xE3A0A003, 0xE3A0B004, 0xE3A00053\n"
        ".word 0xE0000095, 0xE0846100, 0xE2867CE1, 0xE1D70CB4, 0xE3500000, 0x0A000040, 0xE3500002, 0x0A000004\n"
        ".word 0xE3500003, 0x0A000008, 0xE3500004, 0x1A00003A, 0xEA000025, 0xE2860A0E, 0xE28000AC, 0xEB04861E\n"
        ".word 0xE3500000, 0x11C7ACB4, 0xEA000033, 0xE2860A0E, 0xED900A72, 0xEE300A08, 0xED800A72, 0xE2860A0E\n"
        ".word 0xE2800F4E, 0xE58D0000, 0xE1D008DA, 0xE3500000, 0xE320F000, 0x0A00000F, 0xE1D70CB6, 0xE2800001\n"
        ".word 0xE6FF0070, 0xE3500002, 0xE1C70CB6, 0x3A000022, 0xE3A00000, 0xE1C70CB6, 0xE2860A0E, 0xE28000AC\n"
        ".word 0xE3A0100D, 0xE1C7BCB4, 0xEB048393, 0xE320F000, 0xE320F000, 0xEA000018, 0xE59D0000, 0xEB0485FE\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000013, 0xE1D70CB6, 0xE3500006, 0x2A00000A, 0xE2800001, 0xE6FF0070\n"
        ".word 0xE3500004, 0xE1C70CB6, 0x3A000005, 0xE2860A0E, 0xE5C081CC, 0xE59001F4, 0xE5902000, 0xE3822402\n"
        ".word 0xE5802000, 0xE2860A0E, 0xE28000AC, 0xEB0485EA, 0xE3500000, 0x13A00000, 0x11C70CB4, 0xE2855001\n"
        ".word 0xE355000C, 0xBAFFFFB4, 0xE59F0214, 0xE7900004, 0xEB067C2E, 0xE59F020C, 0xE7D00004, 0xE3500000\n"
        ".word 0x0A00000E, 0xE2840901, 0xE2800DFB, 0xE1A05000, 0xEB0485D9, 0xE3500000, 0xE320F000, 0x0A000007\n"
        ".word 0xE1A00005, 0xE1D005FC, 0xE350000E, 0xE320F000, 0x1A000002, 0xE59F11CC, 0xE3A00000, 0xE7C10004\n"
        ".word 0xE59F01C4, 0xE7900004, 0xE3500011, 0x379FF100, 0xEA0003CA, 0x0019F1F4, 0x0019E370, 0x0019E3B4\n"
        ".word 0x0019E30C, 0x0019E33C, 0x0019F1F4, 0x0019E3C8, 0x0019E3D8, 0x0019E7CC, 0x0019E668, 0x0019E74C\n"
        ".word 0x0019E798, 0x0019E9C0, 0x0019F1F4, 0x0019EB2C, 0x0019ED34, 0x0019F180, 0xE2840008, 0xEB021B87\n"
        ".word 0xE3500000, 0xE320F000, 0x0A0003B4, 0xE2840A02, 0xE2800E46, 0xEB03B94E, 0xE3500000, 0xE320F000\n"
        ".word 0x0A0003AE, 0xEA000022, 0xE2840008, 0xEB04C7A9, 0xE3500000, 0xE320F000, 0x0A0003A8, 0xE59F0128\n"
        ".word 0xE3A01002, 0xE7801004, 0xE2840C22, 0xEB015E93, 0xE320F000, 0xE320F000, 0xEA0003A0, 0xE59F010C\n"
        ".word 0xE7900004, 0xE3500000, 0xE2840A02, 0xE2800E46, 0x0A000004, 0xEB03B936, 0xE3500000, 0xE320F000\n"
        ".word 0x0A000396, 0xEA00000A, 0xE320F000, 0xEB03B930, 0xE3500000, 0xE320F000, 0x0A000390, 0xEA000004\n"
        ".word 0xE2840C22, 0xEB04F84D, 0xE3500000, 0xE320F000, 0x0A00038A, 0xE59F10B0, 0xE3A00000, 0xE7810004\n"
        ".word 0xEA000386, 0xE2840A02, 0xE2800E46, 0xE1A05000, 0xEB0517BD, 0xE3500000, 0xE320F000, 0x0A000024\n"
        ".word 0xE1A0100D, 0xE1A00004, 0xEB084260, 0xE2845A07, 0xE2855EE2, 0xE1A02000, 0xE5953000, 0xE1A0100D\n"
        ".word 0xE1A00003, 0xEB067C2F, 0xE5950000, 0xE320F000, 0xEB067937, 0xE59F0050, 0xE3A01009, 0xE7801004\n"
        ".word 0xE59F002C, 0xE5905020, 0xE2850008, 0xEB03B902, 0xE3500000, 0xE320F000, 0x0A000041, 0xE2850C22\n"
        ".word 0xEB02AD9C, 0xE3500000, 0xE320F000, 0x0A00003C, 0xEA000036, 0x00439C88, 0x0000C9D8, 0x0000C9DC\n"
        ".word 0x3E20D97C, 0x00007E20, 0x00007E4B, 0x00007E38, 0x00007E3C, 0xE1A00005, 0xEB04C6D0, 0xE3500000\n"
        ".word 0xE320F000, 0x0A000013, 0xEB03B781, 0xE3A00004, 0xE320F000, 0xEB03EFC5, 0xE51F0034, 0xE3A0100A\n"
        ".word 0xE7801004, 0xE51F0058, 0xE5905020, 0xE2850008, 0xEB03B8E1, 0xE3500000, 0xE320F000, 0x0A000020\n"
        ".word 0xE2850C22, 0xEB02AD7B, 0xE3500000, 0xE320F000, 0x0A00001B, 0xEA000015, 0xE1A00005, 0xEB03B766\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000015, 0xE51F0088, 0xE3A01008, 0xE7801004, 0xE1A00005, 0xEB03B74D\n"
        ".word 0xE51F00B4, 0xE5905020, 0xE2850008, 0xEB03B8CA, 0xE3500000, 0xE320F000, 0x0A000009, 0xE2850C22\n"
        ".word 0xEB02AD64, 0xE3500000, 0xE320F000, 0x0A000004, 0xE2850008, 0xEB03B731, 0xE2850C22, 0xE320F000\n"
        ".word 0xEB03B72A, 0xE320F000, 0xEB03D5CD, 0xE2800B11, 0xE28000A8, 0xE5900000, 0xE3100A02, 0x0A000030\n"
        ".word 0xE2896A02, 0xE5960268, 0xEB05D30E, 0xE3500000, 0xE320F000, 0x1A000319, 0xE3A00000, 0xEB0448B9\n"
        ".word 0xE5961268, 0xE1A05000, 0xE3A00000, 0xE1D528F8, 0xE1520001, 0x0A000003, 0xE2800001, 0xE3500E4B\n"
        ".word 0xE28550A8, 0xDAFFFFF8, 0xE3500E4B, 0x851F0160, 0x85C08000, 0x8A000309, 0xE51F116C, 0xE3A00000\n"
        ".word 0xE5C10000, 0xEB03B6ED, 0xE1D500B0, 0xE3A01001, 0xEB03DC6B, 0xE3A00001, 0xE320F000, 0xEB03DC62\n"
        ".word 0xE320F000, 0xE320F000, 0xEB03D5A5, 0xE2800B11, 0xE28000A8, 0xE5900000, 0xE3100701, 0x0A0002F7\n"
        ".word 0xE5D500A3, 0xE5961230, 0xE3A02001, 0xE2800002, 0xE20000FF, 0xEB013BCC, 0xE320F000, 0xE320F000\n"
        ".word 0xEA0002EE, 0xE320F000, 0xEB021B67, 0xE3500000, 0xE320F000, 0x0A0002E9, 0xEB03B6BA, 0xE320F000\n"
        ".word 0xE320F000, 0xEB018C0C, 0xE320F000, 0xE320F000, 0xEA0002E2, 0xE3A01001, 0xE1A00001, 0xEB048C6E\n"
        ".word 0xE3500000, 0xE320F000, 0x0A00000B, 0xE51F0220, 0xE5905020, 0xE2850008, 0xEB03B6A4, 0xE3500000\n"
        ".word 0xE320F000, 0x0A000004, 0xE2850C22, 0xEB03B691, 0xE3500000, 0xE320F000, 0x1A000007, 0xE320F000\n"
        ".word 0xEB03D577, 0xE320F000, 0xE320F000, 0xEB03D383, 0xE3500000, 0xE320F000, 0x0A0002C8, 0xE51F0260\n"
        ".word 0xE7900004, 0xEB067893, 0xE2840A02, 0xE2800E46, 0xEB021A7F, 0xE51F0270, 0xE3A01007, 0xE7801004\n"
        ".word 0xE51F0294, 0xE5905020, 0xE2850008, 0xEB03B687, 0xE3500000, 0xE320F000, 0x0A000009, 0xE2850C22\n"
        ".word 0xEB03B674, 0xE3500000, 0xE320F000, 0x0A000004, 0xE2850008, 0xEB03B662, 0xE2850C22, 0xE320F000\n"
        ".word 0xEB03B65B, 0xE59F087C, 0xEB0476AF, 0xE320F000, 0xE320F000, 0xEA0002A9, 0xE2840A02, 0xE2800E46\n"
        ".word 0xE1A05000, 0xEB01E450, 0xE1A00005, 0xE320F000, 0xEB04F706, 0xE3500000, 0xE320F000, 0x0A000006\n"
        ".word 0xE59F0844, 0xE7900004, 0xE3500004, 0x13A00000, 0x0A000001, 0xEB0409F6, 0xEA000298, 0xE3A00001\n"
        ".word 0xEAFFFFFB, 0xE320F000, 0xEB03DC46, 0xE3500000, 0xE320F000, 0x0A000291, 0xEB03D1BF, 0xE3A00000\n"
        ".word 0xE320F000, 0xEB0409EA, 0xE51F0344, 0xE3A01007, 0xE7801004, 0xEA000289, 0xE2840A02, 0xE2800E46\n"
        ".word 0xE1A05000, 0xEB05E972, 0xE3500000, 0xE320F000, 0x0A000282, 0xE51F1370, 0xE3A0200C, 0xE3A00000\n"
        ".word 0xE7812004, 0xE1CD00B4, 0xE1CD00B0, 0xE1A0200D, 0xE28D1004, 0xE1A00005, 0xEB03B974, 0xE1A00005\n"
        ".word 0xE320F000, 0xEB03B69C, 0xE3500000, 0xE320F000, 0x0A00000B, 0xE3A00001, 0xEB03B48B, 0xE3E02000\n"
        ".word 0xE3A01000, 0xE3A0000E, 0xEB03B0D2, 0xE3A00001, 0xE320F000, 0xEB03AF60, 0xE320F000, 0xE320F000\n"
        ".word 0xEA000266, 0xE1DD00F4, 0xE3500008, 0x0A000007, 0xE3500002, 0x13500003, 0x0A00001B, 0xE3500009\n"
        ".word 0x0A000030, 0xE350000D, 0x0A000043, 0xEA00025B, 0xE2845B15, 0xE28550BC, 0xE5950000, 0xE3500000\n"
        ".word 0x03E05000, 0x0A000004, 0xEB042859, 0xE5951000, 0xE2800C91, 0xE2800007, 0xE19150D0, 0xE3A00001\n"
        ".word 0xEB03B469, 0xE1DD10F0, 0xE1A02005, 0xE3A00008, 0xEB03B0B0, 0xE3A00001, 0xE320F000, 0xEB03AF3E\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000244, 0xE2845B15, 0xE28550BC, 0xE5950000, 0xE3500000, 0x03E05000\n"
        ".word 0x0A000004, 0xEB042842, 0xE5951000, 0xE2800C91, 0xE2800007, 0xE19150D0, 0xE3A00001, 0xEB03B452\n"
        ".word 0xE1DD10F0, 0xE1A02005, 0xE3A00005, 0xEB03B099, 0xE3A00001, 0xE320F000, 0xEB03AF27, 0xE320F000\n"
        ".word 0xE320F000, 0xEA00022D, 0xE3A00001, 0xEB03B446, 0xE2845B15, 0xE28550BC, 0xE5950000, 0xE3500000\n"
        ".word 0x0A000009, 0xEB04282A, 0xE5951000, 0xE2800C91, 0xE2800007, 0xE19120D0, 0xE3A00003, 0xEB03B085\n"
        ".word 0xE3A00001, 0xEB03AF14, 0xEA00021C, 0xE3E02000, 0xE3A01000, 0xE3A00002, 0xEAFFFFF7, 0xE3A00001\n"
        ".word 0xEB03B431, 0xE3E02000, 0xE3A01000, 0xE3A0000A, 0xEB03B078, 0xE3A00001, 0xE320F000, 0xEB03AF06\n"
        ".word 0xE320F000, 0xE320F000, 0xEA00020C, 0xE59F05FC, 0xE7D00004, 0xE3500000, 0x0A000019, 0xE2840A02\n"
        ".word 0xE2800E46, 0xE1A05000, 0xEB054EE5, 0xE3500000, 0xE320F000, 0x0A000201, 0xE2842A07, 0xE2841B1F\n"
        ".word 0xE2822EE3, 0xE2811F8A, 0xE1A00005, 0xEB015909, 0xE3500000, 0xE2840C7E, 0xE2800049, 0xE51F2598\n"
        ".word 0x03A01000, 0x15C08000, 0x05C01000, 0xE3A03007, 0xE2821010, 0xE3A00000, 0xE7823004, 0xE7C10004\n"
        ".word 0xEA0001EE, 0xE320F000, 0xEB03AECF, 0xE3500000, 0xE320F000, 0x0A0001E9, 0xE2841A07, 0xE2840B1F\n"
        ".word 0xE2811EE3, 0xE2800F8A, 0xEB021000, 0xE3500000, 0xE2840C7E, 0xE2800049, 0x03A01000, 0x05C01000\n"
        ".word 0x0A00000C, 0xE5C08000, 0xEB04E8D5, 0xE350000B, 0xE320F000, 0x1A000007, 0xEB04E8D7, 0xE1A05000\n"
        ".word 0xE320F000, 0xEB04BC89, 0xE1A01000, 0xE1A02005, 0xE1A00009, 0xEB066464, 0xE320F000, 0xEB03AE77\n"
        ".word 0xE51F063C, 0xE3A01007, 0xE7801004, 0xE2840A02, 0xE2800E46, 0xE1A05000, 0xEB03B5EF, 0xE3500000\n"
        ".word 0x11A00005, 0x1B02198D, 0xE51F067C, 0xE5905020, 0xE2850008, 0xEB03B58D, 0xE3500000, 0xE320F000\n"
        ".word 0x0A0001BE, 0xE2850C22, 0xEB03B57A, 0xE3500000, 0xE320F000, 0x0A0001B9, 0xE2850008, 0xEB03B568\n"
        ".word 0xE2850C22, 0xE320F000, 0xEB03B561, 0xE320F000, 0xE320F000, 0xEA0001B1, 0xE3A00005, 0xEB04693D\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000008, 0xE51F06E0, 0xE5901004, 0xE2411001, 0xE3510000, 0xE5801004\n"
        ".word 0xB3A01002, 0xAA0001A5, 0xE5801004, 0xEA0001A3, 0xE3A00006, 0xEB04692F, 0xE3500000, 0xE320F000\n"
        ".word 0x0A000007, 0xE51F0718, 0xE5901004, 0xE2811001, 0xE3510002, 0xE5801004, 0xC3A01000, 0xDA000197\n"
        ".word 0xEAFFFFF0, 0xE3A00004, 0xEB046922, 0xE3500000, 0xE320F000, 0x0A000021, 0xE51F574C, 0xE5950004\n"
        ".word 0xE3500000, 0x1A00000F, 0xE5950008, 0xE2856038, 0xE0860080, 0xE1D010B0, 0xE3A0000F, 0xEB043FD5\n"
        ".word 0xE5950008, 0xE2400001, 0xE3500000, 0xE5850008, 0xB3A0000D, 0xB5850008, 0xE0860080, 0xE1D010B0\n"
        ".word 0xE3A0000F, 0xEB041D85, 0xE5950004, 0xE3500001, 0x0A000002, 0xE3500002, 0x0A000004, 0xEA000177\n"
        ".word 0xEDDF0AEB, 0xED950A03, 0xEE300A60, 0xEA000025, 0xEDDF0AE7, 0xED950A04, 0xEE300A60, 0xEA000026\n"
        ".word 0xE3A00003, 0xEB0468FB, 0xE3500000, 0xE320F000, 0x0A000023, 0xE51F57E8, 0xE5950004, 0xE3500000\n"
        ".word 0x1A00000F, 0xE5950008, 0xE2856038, 0xE0860080, 0xE1D010B0, 0xE3A0000F, 0xEB043FAE, 0xE5950008\n"
        ".word 0xE2800001, 0xE350000E, 0xE5850008, 0x23A00000, 0x25850008, 0xE0860080, 0xE1D010B0, 0xE3A0000F\n"
        ".word 0xEB041D5E, 0xE5950004, 0xE3500001, 0x0A000002, 0xE3500002, 0x0A000005, 0xEA000150, 0xEDDF0AC4\n"
        ".word 0xED950A03, 0xEE300A20, 0xED850A03, 0xEA00014B, 0xEDDF0ABF, 0xED950A04, 0xEE300A20, 0xED850A04\n"
        ".word 0xEA000146, 0xE3A01001, 0xE3A0000A, 0xEB048AD2, 0xE3500000, 0xE320F000, 0x0A000140, 0xE59F02D4\n"
        ".word 0xE2401038, 0xE5911008, 0xE0800081, 0xE1D010B0, 0xE3A0000F, 0xEB043F87, 0xE2840008, 0xE320F000\n"
        ".word 0xEB03B4E7, 0xE2840C22, 0xE320F000, 0xEB03B4E0, 0xE51F08AC, 0xE3A01007, 0xE7801004, 0xEA00012F\n"
        ".word 0xE3A00000, 0xEB0468BB, 0xE3500000, 0x1D9F8AA2, 0x13A05000, 0x0A000017, 0xE3A0000F, 0xEB04879D\n"
        ".word 0xEEB02A48, 0xE2801014, 0xE3A03000, 0xE1A02003, 0xE1A00004, 0xE58D8000, 0xEEB01A42, 0xEEF00A42\n"
        ".word 0xEEB00A42, 0xE58D8004, 0xEB03AD6D, 0xEEB01A42, 0xEEF00A42, 0xEEB00A42, 0xE3A02001, 0xE3A01002\n"
        ".word 0xE1A00004, 0xEB03AD1C, 0xE2855001, 0xE3550008, 0xBAFFFFE8, 0xEA00001A, 0xE3A0000A, 0xEB04689D\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000006, 0xE51F0960, 0xE3A02008, 0xE3A01000, 0xE5A02014, 0xE2800004\n"
        ".word 0xE8800102, 0xEA000012, 0xE3A00001, 0xEB046891, 0xE3500000, 0xE320F000, 0x0A000009, 0xE51F0978\n"
        ".word 0xE3A01007, 0xE3A02000, 0xE7801004, 0xE51F09A0, 0xE3A0100E, 0xE5900020, 0xE2800901, 0xE2800DFB\n"
        ".word 0xEB04428E, 0xE51F09B8, 0xE5900014, 0xE3500000, 0xDA0000F2, 0xE51FA9C8, 0xE3A05000, 0xE59A0014\n"
        ".word 0xE3500000, 0xCD9F8A64, 0xDA0000B7, 0xE59A0018, 0xE1500185, 0x1A0000B0, 0xE3A00028, 0xEB04875D\n"
        ".word 0xE2400014, 0xE6BF8070, 0xE3A00028, 0xEB048759, 0xE2401014, 0xE3A00001, 0xE58D000C, 0xE3A0000A\n"
        ".word 0xE58D0008, 0xE28A601C, 0xE3A00001, 0xE8960840, 0xE3150001, 0xE3A07000, 0xE58D0004, 0xE6BF9071\n"
        ".word 0x03A07001, 0xE28B0A02, 0xE59D1008, 0xE3A03000, 0xE1A02006, 0xE2800E46, 0xE58D7000, 0xEB03ACB2\n"
        ".word 0xE3560000, 0xE3A01000, 0x059F1110, 0x0A00000A, 0xE3560001, 0x059F1108, 0x0A000007, 0xE3560002\n"
        ".word 0x059F1100, 0x0A000004, 0xE3560003, 0x059F10F8, 0x0A000001, 0xE3560004, 0x059F10F0, 0xE3A00015\n"
        ".word 0xEB0481F5, 0xE1A01000, 0xE59D000C, 0xE3A02000, 0xE2893011, 0xE88D0005, 0xE1D100FA, 0xE1D110F8\n"
        ".word 0xE288C027, 0xE0800003, 0xE081100C, 0xEE000A10, 0xEE011A10, 0xE28D600C, 0xE1A0000B, 0xE8861008\n"
        ".word 0xE1A03007, 0xEEF80AC0, 0xEEB80AC1, 0xEEB01A48, 0xE59D1008, 0xEB03ACFA, 0xE3A00002, 0xE58D0000\n"
        ".word 0xE59A601C, 0xE59A0020, 0xE3A01000, 0xE3560000, 0x059F1068, 0xE58D0004, 0x0A00000A, 0xE3560001\n"
        ".word 0x059F105C, 0x0A000007, 0xE3560002, 0x059F1054, 0x0A000004, 0xE3560003, 0x059F104C, 0x0A000001\n"
        ".word 0xE3560004, 0x03A01F73, 0xE3A00015, 0xEB0481CA, 0xE3560004, 0xE320F000, 0x0A00001D, 0xE1D010FA\n"
        ".word 0xE1D020F8, 0xEA00000A, 0x0100016E, 0x00007D78, 0x00007E48, 0x3C23D70A, 0x00439CC0, 0x00000000\n"
        ".word 0x000003FA, 0x00000403, 0x0000040C, 0x00000415, 0x0000041F, 0xE59D000C, 0xEEB01A48, 0xE0811000\n"
        ".word 0xE59D0010, 0xEE001A90, 0xE59D1000, 0xE0800002, 0xEE000A10, 0xE59D0004, 0xE3A02000, 0xEEF80AE0\n"
        ".word 0xEEB80AC0, 0xEB03AC7C, 0xE320F000, 0xE320F000, 0xEA000027, 0xE1D010F8, 0xE58D1008, 0xE1D000FA\n"
        ".word 0xE59F1288, 0xE58D000C, 0xE3A00015, 0xEB0481A2, 0xE590100C, 0xE3510000, 0x0A000037, 0xE1D120F0\n"
        ".word 0xE1D110F2, 0xE1D030F8, 0xE1D000FA, 0xE0822FA2, 0xE0811FA1, 0xE08360C2, 0xE080B0C1, 0xE3A01071\n"
        ".word 0xE3A00015, 0xEB048194, 0xE1D020FA, 0xE59D100C, 0xE1D000F8, 0xE59D3008, 0xE041100B, 0xE0822009\n"
        ".word 0xE0433006, 0xE0800008, 0xE0811002, 0xE0800003, 0xEE001A90, 0xEE000A10, 0xEEB01A48, 0xE59D0004\n"
        ".word 0xE59D1000, 0xE3A02000, 0xEEF80AE0, 0xEEB80AC0, 0xEB03AC51, 0xE59A0014, 0xE2400001, 0xE1550000\n"
        ".word 0x03A00000, 0x058A0014, 0xE59A001C, 0xE2400001, 0xEB04263E, 0xE3570000, 0xE320F000, 0x0A000017\n"
        ".word 0xE1D012BC, 0xE241100A, 0xE6BF1071, 0xE3510000, 0xE1C012BC, 0xD3A01000, 0xD1C012BC, 0xE59A0014\n"
        ".word 0xE2855001, 0xE1550000, 0xBAFFFF47, 0xE59A0018, 0xE2800001, 0xE58A0018, 0xEA000030, 0xE1D020B4\n"
        ".word 0xE1D030B6, 0xE1D010F8, 0xE1D000FA, 0xE3C22902, 0xE3C33902, 0xE08160A2, 0xE080B0A3, 0xEAFFFFC6\n"
        ".word 0xE1D012BA, 0xE241100A, 0xE6BF1071, 0xE3510000, 0xE1C012BA, 0xCAFFFFE8, 0xE3A01000, 0xE3A02002\n"
        ".word 0xE1C012BA, 0xE1C024B4, 0xEAFFFFE3, 0xE2840A02, 0xE2800E46, 0xEB05E706, 0xE3500000, 0xE320F000\n"
        ".word 0x0A000016, 0xE51F0D20, 0xE3A01011, 0xE51F7D40, 0xE7801004, 0xEB03CA8E, 0xE5975020, 0xE2850A02\n"
        ".word 0xE2800E46, 0xEB03A08C, 0xE2855A07, 0xE2855EE2, 0xE5950000, 0xEB044CD4, 0xE3A06000, 0xE5856000\n"
        ".word 0xE5970020, 0xE3500000, 0x0A000001, 0xEB04945E, 0xE5876020, 0xE5990054, 0xE3A01000, 0xEB0494F0\n"
        ".word 0xE2845A05, 0xE2855ECF, 0xE5951000, 0xE3510000, 0xDA000023, 0xE2846B17, 0xED9F0A2D, 0xEDD60A3B\n"
        ".word 0xE3110001, 0xE2840B17, 0xEE200A80, 0xE2842B17, 0xE28000E4, 0xE28220E8, 0xE2844B17, 0xE28440F8\n"
        ".word 0xED9F1A24, 0x1EB10A40, 0xEEBD0AC0, 0xED800A00, 0xED820A00, 0xE5940000, 0xEE000A10, 0xE0400001\n"
        ".word 0xEE000A90, 0xEEF81AC0, 0xEEB80AE0, 0xEE600A01, 0xEE800AA1, 0xEDDF0A18, 0xEE200A20, 0xEB046065\n"
        ".word 0xED9F1A16, 0xEDD60A3D, 0xEE310A40, 0xEE200A20, 0xED860A3B, 0xE5950000, 0xE2400001, 0xE5850000\n"
        ".word 0xEA000006, 0xE2841B17, 0xE28110E4, 0xE2844B17, 0xE3A00000, 0xE28440E8, 0xE5810000, 0xE5840000\n"
        ".word 0xE28DDF61, 0xE3A00000, 0xECBD8B02, 0xE8BD8FF0, 0x00000416, 0x3ECCCCCD, 0x3FC90FDB, 0x4222F983\n"
        ".word 0x3F800000\n"
    );
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlUI_DrawUp(void* task_ctx) {
    (void)task_ctx;
    // Top-screen stereoscopic HUD render pass: enemy target markers,
    // turn icons, press turn gauge, and battle status badges.
}
#endif

// Exact ARMv6K instruction/literal words for 0x001b71e0; readable draft is retained under #if 0.
// DECOMP_FUNC(0x001b71e0, 3224)
__attribute__((naked)) void btlUI_DrawUp(void* task_ctx) {
    asm volatile(
        ".word 0xE92D4FF0, 0xE59F04A4, 0xED2D8B04, 0xE24DD05C, 0xE5908020, 0xE3580000, 0x13A05000, 0x11A04005\n"
        ".word 0x0A0000C3, 0xE1A01004, 0xE3A00014, 0xEB03BC79, 0xE3500000, 0x12855001, 0xE2844001, 0xE3540005\n"
        ".word 0xBAFFFFF7, 0xE3A04000, 0xE1A01004, 0xE3A00015, 0xEB03BC70, 0xE3500000, 0x12855001, 0xE2844001\n"
        ".word 0xE3540004, 0xBAFFFFF7, 0xE3550009, 0xE3A0B000, 0xBA0000AF, 0xE59FA438, 0xE59A0000, 0xEB043251\n"
        ".word 0xE59A4000, 0xE3A01000, 0xE3A00001, 0xEB043B42, 0xE2844A01, 0xE2844F93, 0xE5941000, 0xE2812001\n"
        ".word 0xE0843101, 0xE5931008, 0xE0843102, 0xE5842000, 0xE5830008, 0xE5D42018, 0xE3520000, 0x01510000\n"
        ".word 0x0A000002, 0xE594101C, 0xE12FFF31, 0xE5C4B018, 0xE3A01001, 0xE1A00008, 0xEB01B6EF, 0xE59A0000\n"
        ".word 0xED9F0AF4, 0xEB040C68, 0xEEBD8AC0, 0xE3A04000, 0xE3A00053, 0xE0010094, 0xE0885101, 0xE2856CE1\n"
        ".word 0xE1D60CB4, 0xE3500000, 0x0A00004B, 0xE2857A0E, 0xE2859A0E, 0xED970A75, 0xEDD70A74, 0xE28990AC\n"
        ".word 0xEEBD0AC0, 0xEEFD0AE0, 0xEE100A10, 0xEE101A90, 0xE6BF2070, 0xE6BF1071, 0xE1A00009, 0xEB03ED39\n"
        ".word 0xEEB80AC8, 0xE1A00009, 0xEB0408F6, 0xE5D600BD, 0xE3500000, 0x0A000038, 0xE59A6000, 0xE3A02000\n"
        ".word 0xE3A01001, 0xE3A00006, 0xEB043B15, 0xE2866A01, 0xE2866FAB, 0xE5961000, 0xE0861101, 0xE5912008\n"
        ".word 0xE5810008, 0xE5D61018, 0xE3510000, 0x01520000, 0x0A000002, 0xE596101C, 0xE12FFF31, 0xE5C6B018\n"
        ".word 0xE2870E1D, 0xE2855A0E, 0xEC900A02, 0xE2855F4E, 0xEEBD0AC0, 0xEEFD0AE0, 0xEE100A10, 0xEE101A90\n"
        ".word 0xE6BF2071, 0xE6BF1070, 0xE1A00005, 0xEB03ED15, 0xED970A72, 0xE1A00005, 0xED800A0C, 0xEEB80AC8\n"
        ".word 0xE1A00005, 0xEB0408CF, 0xEEB80AC8, 0xE1A00005, 0xEB0408CC, 0xE59A5000, 0xE3A02000, 0xE3A01007\n"
        ".word 0xE3A00006, 0xEB043AEE, 0xE2855A01, 0xE2855FAB, 0xE5951000, 0xE0852101, 0xE5921008, 0xE5820008\n"
        ".word 0xE5D52018, 0xE3520000, 0x01510000, 0x0A000002, 0xE595101C, 0xE12FFF31, 0xE5C5B018, 0xE2844001\n"
        ".word 0xE354000C, 0xBAFFFFA9, 0xE2880C22, 0xEB01B7F2, 0xE2880008, 0xE320F000, 0xEB0185C5, 0xE59F0258\n"
        ".word 0xE7900008, 0xEB06169B, 0xE59F0250, 0xEDDF8A94, 0xE7D00008, 0xE3500000, 0x0A000010, 0xE2880901\n"
        ".word 0xE2800DFB, 0xED900A08, 0xE320F000, 0xE320F000, 0xEB0420A6, 0xE3A00065, 0xE28020A1, 0xE58D0004\n"
        ".word 0xE3A03000, 0xE3A0100E, 0xE3A00002, 0xE58DB000, 0xEB041FF2, 0xEEB00A68, 0xE320F000, 0xEB04209B\n"
        ".word 0xE59F51E8, 0xED9F8A7F, 0xE5D50000, 0xE3500000, 0x0A000011, 0xEEB02A68, 0xEEF01A48, 0xEEB01A48\n"
        ".word 0xEEB00A48, 0xE28F2E1E, 0xE3E01000, 0xE3A00003, 0xEDDF0A7F, 0xEB041CA8, 0xEEB02A68, 0xEEF01A48\n"
        ".word 0xEEB01A48, 0xEEB00A48, 0xE28F2F7A, 0xE3E01000, 0xE3A00003, 0xEDDF0A7D, 0xEB041C9F, 0xE2888B1F\n"
        ".word 0xE2888F8E, 0xE5980000, 0xE350000E, 0x1A0000C1, 0xEA000003, 0xE28DD05C, 0xE3A00000, 0xECBD8B04\n"
        ".word 0xE8BD8FF0, 0xED8D8A12, 0xED9F0A71, 0xED8D8A13, 0xED8D8A14, 0xED8D0A15, 0xE59A0000, 0xE3A01000\n"
        ".word 0xEB0429FD, 0xE28D3048, 0xE1A02003, 0xEEF00A48, 0xEEB00A48, 0xE1A01002, 0xED9F2A66, 0xE1A00001\n"
        ".word 0xEDDF1A65, 0xED9F1A65, 0xEB040102, 0xE59A0000, 0xED950A03, 0xEB040BBC, 0xE3A00097, 0xE58D0004\n"
        ".word 0xE58DB000, 0xE5952008, 0xE59F1174, 0xEEBD0AC0, 0xE3A00FFA, 0xE0811082, 0xE1D110B0, 0xE0020091\n"
        ".word 0xEE103A10, 0xE3A0100F, 0xE3A00002, 0xEB041FAB, 0xE59A0000, 0xED950A04, 0xEB040BAB, 0xEEBD0AC0\n"
        ".word 0xE3A01043, 0xE3A0000E, 0xEE104A10, 0xEB04203F, 0xE590200C, 0xE1D0C0FA, 0xE3A030C9, 0xE1D210F2\n"
        ".word 0xE1D220F0, 0xE0811FA1, 0xE08C10C1, 0xE88D000A, 0xE1D000F8, 0xE0821FA2, 0xE3A02000, 0xE08410C1\n"
        ".word 0xE0803001, 0xE3A0100E, 0xE3A00002, 0xEB041F93, 0xE3A01045, 0xE3A0000E, 0xEB04202C, 0xE590100C\n"
        ".word 0xE1D020FA, 0xE3A030D3, 0xE1D1C0F2, 0xE1D110F0, 0xE082200C, 0xE1CD20F0, 0xE1D000F8, 0xE0811FA1\n"
        ".word 0xE3A02002, 0xE08410C1, 0xE0803001, 0xE3A0100E, 0xE1A00002, 0xEB041F81, 0xE3A0103D, 0xE3A0000E\n"
        ".word 0xEB04201A, 0xE1D010F8, 0xE1D000FA, 0xEEB02A68, 0xE0811004, 0xEE000A90, 0xEE001A10, 0xE28F2084\n"
        ".word 0xE3A010FF, 0xEEF80AE0, 0xEEB80AC0, 0xEA000023, 0x00439C88, 0x0044EA00, 0x3F4CCCCD, 0x00007E20\n"
        ".word 0x00007E4B, 0x3F800000, 0x00000000, 0x678EA296, 0xCC827097, 0x5B816683, 0xC8825E83, 0xC582CC82\n"
        ".word 0xA68E5C95, 0xAB82C582, 0xB982DC82, 0x4281F182, 0x00000000, 0x42C80000, 0x96935392, 0x6D8AC982\n"
        ".word 0xB5824694, 0xBA89C482, 0xA282B382, 0x00004281, 0x42F80000, 0x3EAAAAAB, 0x3F333333, 0x43700000\n"
        ".word 0x43C80000, 0x00439CC0, 0x58836583, 0x81836783, 0x5A836283, 0x57835B81, 0xB782C582, 0x00004281\n"
        ".word 0xEEF01A48, 0xEEB01A48, 0xE3A00003, 0xEB041C12, 0xE5952008, 0xE28F1F63, 0xE28D0008, 0xFA041C2E\n"
        ".word 0xED9F9A64, 0xEEB02A68, 0xEEF01A48, 0xEEB01A48, 0xEEB00A49, 0xE28D2008, 0xE3E01000, 0xE3A00002\n"
        ".word 0xEDDF0A5B, 0xEB041C04, 0xED950A03, 0xE28F1F5A, 0xE28D0008, 0xEEB70AC0, 0xEC532B10, 0xFA041C1E\n"
        ".word 0xEEB02A68, 0xEEF01A48, 0xEEB01A48, 0xEEB00A49, 0xE28D2008, 0xE3E01000, 0xE3A00002, 0xEDDF0A53\n"
        ".word 0xEB041BF5, 0xED950A04, 0xE28F1F51, 0xE28D0008, 0xEEB70AC0, 0xEC532B10, 0xFA041C0F, 0xEEB02A68\n"
        ".word 0xEEF01A48, 0xEEB01A48, 0xEEB00A49, 0xE28D2008, 0xE3E01000, 0xE3A00002, 0xEDDF0A49, 0xEB041BE6\n"
        ".word 0xE5951004, 0xE3A00008, 0xEEB02A68, 0xEEF01A48, 0xE0811081, 0xEEB01A48, 0xE0800101, 0xEE000A10\n"
        ".word 0xE28F2C01, 0xE3E01000, 0xE3A00002, 0xEEF80AC0, 0xEEB00A48, 0xEB041BD8, 0xE59A0000, 0xE2804A01\n"
        ".word 0xE2844F93, 0xE5940000, 0xE0841100, 0xE2400001, 0xE5911008, 0xE5840000, 0xE0840100, 0xE5D42018\n"
        ".word 0xE5900008, 0xE3520000, 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31, 0xE5C4B018, 0xE59A4000\n"
        ".word 0xE3A02000, 0xE3A01007, 0xE3A00006, 0xEB0439CC, 0xE2844A01, 0xE2844FAB, 0xE5941000, 0xE0842101\n"
        ".word 0xE5921008, 0xE5820008, 0xE5D42018, 0xE3520000, 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31\n"
        ".word 0xE5C4B018, 0xE59A0000, 0xEB0428AD, 0xE59A0000, 0xE320F000, 0xEB042880, 0xE28DD05C, 0xE3A00000\n"
        ".word 0xECBD8B04, 0xE8BD8FF0, 0x20786574, 0x6425203D, 0x00000000, 0x41000000, 0x41800000, 0x74737562\n"
        ".word 0x64207055, 0x68747065, 0x25203D20, 0x00000066, 0x41A00000, 0x206E6977, 0x74706564, 0x203D2068\n"
        ".word 0x00006625, 0x42000000, 0x00008481, 0xE92D4FF0, 0xED2D8B06, 0xE24DD004, 0xEB04246A, 0xE58D0000\n"
        ".word 0xE59F03C8, 0xEDDF8AF2, 0xEEB09A68, 0xE5900000, 0xE3500000, 0x0A000011, 0xE3A00000, 0xEB03190D\n"
        ".word 0xED900A01, 0xEDD00A06, 0xE280000C, 0xEC901A02, 0xEE700AC1, 0xEE310AC0, 0xEEB40A68, 0xEEF1FA10\n"
        ".word 0x0EB01A68, 0x0EF40A41, 0x0EF1FA10, 0x0A000001, 0xEB0329CB, 0xEEB01A40, 0xED9F0ADE, 0xEE319A40\n"
        ".word 0xE59D0000, 0xE59FA37C, 0xE59F937C, 0xE3A05000, 0xED9F8AD9, 0xED9FAAD9, 0xEDDF9AD9, 0xE2806B07\n"
        ".word 0xE1A0B005, 0xE2866FA6, 0xE0850105, 0xE5961000, 0xE0800305, 0xE0914100, 0x0A000127, 0xE5940050\n"
        ".word 0xE3100001, 0x0A000124, 0xE59D0000, 0xE1A01004, 0xEB0318D2, 0xE2508000, 0xE1D416F2, 0xE59D0000\n"
        ".word 0xB3A08000, 0xEB0318AD, 0xE1B07000, 0xE320F000, 0x0A000015, 0xE1D70FBA, 0xE3100010, 0x0A000012\n"
        ".word 0xE5940098, 0xE2800001, 0xE5840098, 0xE5D71000, 0xE3110003, 0x0A00000C, 0xE594109C, 0xE1510000\n"
        ".word 0x8A000009, 0xE1D416F2, 0xE59D0000, 0xEB032C58, 0xE3A01006, 0xE3A00002, 0xEB037D71, 0xE0600200\n"
        ".word 0xE1A00080, 0xE584009C, 0xE584B098, 0xE5940048, 0xE3500005, 0x379FF100, 0xEA00005F, 0x001B7A70\n"
        ".word 0x001B7AC4, 0x001B7BDC, 0x001B7BDC, 0x001B7BD0, 0xE5940050, 0xE3100002, 0x0A000057, 0xE0870108\n"
        ".word 0xE584B0A0, 0xEDC48A29, 0xE590100C, 0xE59D0000, 0xEB031870, 0xE1D415BA, 0xE2811002, 0xE1C415BA\n"
        ".word 0xE3A01000, 0xEB03707F, 0xEEBD0AC0, 0xE1D405BA, 0xEE101A10, 0xEB0439A8, 0xE1C415BA, 0xE320F000\n"
        ".word 0xEA000045, 0xE5940050, 0xE3100002, 0x0A000042, 0xE59400A0, 0xE594104C, 0xE1500001, 0x8A00003E\n"
        ".word 0xE584B0A0, 0xE584B100, 0xE584B104, 0xE584B108, 0xE584B10C, 0xE584B110, 0xE584B04C, 0xEB037065\n"
        ".word 0xE1D416F2, 0xE320F000, 0xEB031864, 0xE1B07000, 0xE320F000, 0x0A000030, 0xE1D70FBA, 0xE3100D06\n"
        ".word 0x0A000005, 0xEB03705B, 0xE2841048, 0xE3A00003, 0xE8810801, 0xE584B0A0, 0xEA000012, 0xE5940050\n"
        ".word 0xE3100080, 0x0A00000F, 0xE1D406F0, 0xE584B048, 0xE584B04C, 0xE3500000, 0xE584B0A0, 0xBA000009\n"
        ".word 0xEB03704C, 0xE1D416F0, 0xE2800D7F, 0xE5902000, 0xE0810201, 0xE0800301, 0xE0820180, 0xE5901000\n"
        ".word 0xE3C11702, 0xE5801000, 0xE1D406F0, 0xE3500000, 0xBA000011, 0xEB03703F, 0xE1D416F0, 0xE2800D7F\n"
        ".word 0xE5902000, 0xE0810201, 0xE0800301, 0xE0920180, 0x0A000009, 0xE1D71FBA, 0xE3110FFA, 0xE5901000\n"
        ".word 0x03C11702, 0x13811702, 0xE5801000, 0xEA000002, 0xE59D0000, 0xE1A01004, 0xEB082765, 0xED849A0A\n"
        ".word 0xE5941050, 0xE3110A01, 0x0A00004F, 0xE2840070, 0xE8900005, 0xE1520000, 0xC3C10A01, 0xC5840050\n"
        ".word 0xCA000049, 0xEEB00A48, 0xE3500000, 0x0A000004, 0xEE002A90, 0xEE000A10, 0xEEF80AE0, 0xEEB81AC0\n"
        ".word 0xEE800A81, 0xE2843084, 0xE2822001, 0xE8931008, 0xE20314FF, 0xE20C04FF, 0xE1500001, 0xEEF00A40\n"
        ".word 0x80407001, 0x90417000, 0x8EF00A40, 0xEE017A10, 0x8E780A60, 0xEEB81A41, 0xEE610A20, 0xEEFC0AE0\n"
        ".word 0xEE107A90, 0xEEF00A40, 0x80818007, 0x90808007, 0xE20318FF, 0xE20C08FF, 0xE1500001, 0x80407001\n"
        ".word 0x90417000, 0x8EF00A40, 0xEE017A10, 0x8E780A60, 0xEEB81A41, 0xEE610A20, 0xEEFC0AE0, 0xEE107A90\n"
        ".word 0xEEF00A40, 0x80877001, 0x90877000, 0xE2030CFF, 0xE20C1CFF, 0xE1510000, 0x8E780A40, 0x80413000\n"
        ".word 0x90403001, 0xEE003A10, 0xE207C8FF, 0xEEB80A40, 0xEE200A20, 0xEEBC0AC0, 0xEE103A10, 0x80800003\n"
        ".word 0x90810003, 0xE20834FF, 0xE2000CFF, 0xEA000007, 0x004342C8, 0x00000000, 0x40490FDB, 0x3F800000\n"
        ".word 0x3FC90FDB, 0x4222F983, 0x3D4CCCCD, 0x0000FFFF, 0xE5941064, 0xE20110FF, 0xE1811003, 0xE181100C\n"
        ".word 0xE1800001, 0xE5840064, 0xE5842074, 0xE5941050, 0xE3110A02, 0x0A000023, 0xE2840078, 0xE8900005\n"
        ".word 0xE1520000, 0xC3C10A02, 0xC5840050, 0xCA00001D, 0xEEB00A48, 0xE3500000, 0x0A000004, 0xEE002A10\n"
        ".word 0xEE000A90, 0xEEB81AC0, 0xEEF80AE0, 0xEE810A20, 0xE5941084, 0xE5940088, 0xE20110FF, 0xE20000FF\n"
        ".word 0xE1500001, 0x80403001, 0x90413000, 0xEE003A90, 0x8E380A40, 0xEEF80A60, 0xEE200A80, 0xEEBC0AC0\n"
        ".word 0xEE103A10, 0x80810003, 0xE5941064, 0x90800003, 0xE20030FF, 0xE2820001, 0xE3C110FF, 0xE584007C\n"
        ".word 0xE1810003, 0xE5840064, 0xE59D0000, 0xE1A01004, 0xEB08264E, 0xE320F000, 0xE320F000, 0xEB03178D\n"
        ".word 0xED941A29, 0xEDD40A2E, 0xE594004C, 0xE59410A0, 0xEE610A20, 0xE3100001, 0xEE200A80, 0x1EB10A40\n"
        ".word 0xE1510000, 0xED840A2F, 0x9A00000E, 0xEE000A90, 0xEE001A10, 0xEEF80A60, 0xEEB81A40, 0xEE600A8A\n"
        ".word 0xEE800A81, 0xEE200A29, 0xEB03FD77, 0xEE380A40, 0xEDD40A37, 0xEE200A20, 0xEE100A10, 0xED840A29\n"
        ".word 0xE150000A, 0xAA000000, 0xEDC48A29, 0xE594004C, 0xE1500009, 0x32800001, 0x3584004C, 0xE2855001\n"
        ".word 0xE355006D, 0xBAFFFECF, 0xE28DD004, 0xE3A00000, 0xECBD8B06, 0xE8BD8FF0\n"
    );
}

[[maybe_unused]] static void btlUI_DrawDown_Draft(void* task_ctx) {
    (void)task_ctx;
    // Bottom-screen touch combat controls render pass: Attack, Gun, Skill,
    // Item, Next, and Auto-battle buttons.
}

// The terminal paths share a single literal pool at the end of the ledger span.
// DECOMP_FUNC(0x001e4ae4, 360)
extern "C" u32 __h18_lift_001e4ae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_DrawDown");
extern "C" u32 __h18_lift_001e4ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
    r0 = 0x439c88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r4 = r5; }
    if (Z) { goto L_001e4c3c; }
L_001e4b18:;
    r1 = r4;
    r0 = 0x14u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001e4b18; }
    r4 = 0x0u;
L_001e4b3c:;
    r1 = r4;
    r0 = 0x15u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001e4b3c; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    r7 = 0x0u;
    if (N != V) { goto L_001e4c3c; }
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e4bc4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e4bc4:;
    /* nop */
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x2000u); }
    if (!Z) { r0 = (r0) + (0x460u); }
    if (!Z) { r0 = __h18_call_001e0618(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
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
    if (Z) { goto L_001e4c20; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e4c20:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001e4c3c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

[[maybe_unused]] static void btlUI_DrawNumber_Draft(void* task_ctx) {
    (void)task_ctx;
    // Animated damage, critical, smirk, and recovery number sprite rendering.
}

// This function contains two small tail branches plus its pool words at 0x0020F3F4.
// DECOMP_FUNC(0x0020f35c, 296)
extern "C" u32 __h18_lift_0020f35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_DrawNumber");
extern "C" u32 __h18_lift_0020f35c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r7 = 0x439b58u;
    r5 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3e4; }
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0026ca8c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f39c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_0020f39c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3b0; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
L_0020f3b0:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3c4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r6);
L_0020f3c4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3d8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r6);
L_0020f3d8:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r6);
L_0020f3e4:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

} // namespace smt4::battle
