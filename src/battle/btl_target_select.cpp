#include "battle/target_select.h"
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


extern "C" u32 __h18_call_00281adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00281adc"); // 0x00281adc
extern "C" u32 __h18_call_00286834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286834"); // 0x00286834
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4


namespace smt4::battle {

BtlTargetSelectWork* g_pBtlTargetSelectWork = nullptr;
 // 0x00439C60

extern "C" {
    void* AsdRef_Get(void* handle);                 // 0x002c0ac8
    void ui_func_00342b54(void* resource);           // 0x00342b54
    void ui_func_0034946c(void* resource);           // 0x0034946c
    u32  ui_func_002bf9f0(void* resource);           // 0x002bf9f0
    void camp_func_003428a4(void* object);           // 0x003428a4
}

extern "C" {
    void* engine_func_002c54f0(u32 size_a, u32 size_b, u32 unk2, u32 struct_size, u32 count); // 0x002c54f0
    void* engine_func_002c23f8(u32 size, void* parent);                                       // 0x002c23f8
    void* ui_func_003431f4(void* reticle);                                                    // 0x003431f4
    void* __aeabi_vec_ctor_nocookie_nodtor(void* ptr, const void* ctor, u32 stride, u32 count); // 0x002c5f58
    void* camp_func_002c4c00(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work, void* parent_work); // 0x002c4c00
    void  engine_func_002c3344(void* obj);                                                    // 0x002c3344
    void  engine_func_002c32f8(void* obj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, const void* a7, u32 a8, u32 a9, u32 a10); // 0x002c32f8
    void  engine_func_002bdb2c(void* list, u32 a1, u32 a2, void* a3, u32 a4, f32 a5);         // 0x002bdb2c
    void  engine_func_002eb72c(void* list, u32 a1);                                           // 0x002eb72c
    void  ui_func_003093e8();                                                                 // 0x003093e8
    void  ui_func_00349468();                                                                 // 0x00349468
    extern const u32 g_CursorAnimVtable_00420504;                                             // 0x00420504
    extern const u32 g_TargetSelectDesc_00401844;                                             // 0x00401844
}

void btlTargetSelect_Calc(void*);
void btlTargetSelect_DrawUp(void*);

// DECOMP_FUNC(0x002e8294, 604)
void btlTargetSelect_Init(void* parent_work) {
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kReticleSize = 0x12C;
    static constexpr u32 kCursorSize = 0x60;
    static constexpr u32 kCursorElemStride = 0x10;
    static constexpr u32 kCursorElemCount = 5;
    static constexpr f32 kCursorInitY = 40.0f;
    static constexpr s32 kCalcTag = 2;
    static constexpr s32 kDrawUpLeftTag = 0x7A;
    static constexpr s32 kDrawUpRightTag = 0xD8;
    static constexpr u32 kListType = 0x14;
    static constexpr u32 kListTag = 0x71;

    BtlTargetSelectWork* const work = static_cast<BtlTargetSelectWork*>(
        engine_func_002c54f0(kAllocSize, kAllocSize, 0, sizeof(BtlTargetSelectWork), 1));
    g_pBtlTargetSelectWork = work;

    void* reticle = engine_func_002c23f8(kReticleSize, parent_work);
    if (reticle != nullptr) {
        reticle = ui_func_003431f4(reticle);
    }
    work->reticle_data = reticle;

    u8* cursor = static_cast<u8*>(engine_func_002c23f8(kCursorSize, parent_work));
    if (cursor != nullptr) {
        *reinterpret_cast<const void**>(cursor) = &g_CursorAnimVtable_00420504;
        u8* const elems = static_cast<u8*>(__aeabi_vec_ctor_nocookie_nodtor(
            cursor + 4,
            reinterpret_cast<const void*>(&ui_func_00349468),
            kCursorElemStride,
            kCursorElemCount));
        cursor = elems - 4;
        cursor[0x13] = 0;
        cursor[0x23] = 0;
        cursor[0x33] = 0;
        cursor[0x43] = 0;
        cursor[0x53] = 0;
        *reinterpret_cast<f32*>(cursor + 0x58) = 0.0f;
        *reinterpret_cast<f32*>(cursor + 0x5C) = kCursorInitY;
    }
    work->cursor_anim = cursor;
    work->flag_08 = 0;

    void* const root_parent = *static_cast<void* const*>(parent_work);
    void* const calc_task = camp_func_002c4c00(
        "btlTargetSelect Calc",
        kCalcTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlTargetSelect_Calc),
        reinterpret_cast<const void*>(&ui_func_003093e8),
        work,
        root_parent);
    *reinterpret_cast<void**>(static_cast<u8*>(parent_work) + 0x1C) = calc_task;

    camp_func_002c4c00(
        "btlTargetSelect DrawUpL",
        kDrawUpLeftTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlTargetSelect_DrawUp),
        nullptr,
        work,
        calc_task);

    camp_func_002c4c00(
        "btlTargetSelect DrawUpR",
        kDrawUpRightTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlTargetSelect_DrawUp),
        nullptr,
        work,
        *reinterpret_cast<void**>(static_cast<u8*>(parent_work) + 0x1C));

    engine_func_002c3344(work->pad_0C);
    engine_func_002c32f8(
        work->pad_0C,
        0,
        0,
        0,
        0,
        0,
        0,
        &g_TargetSelectDesc_00401844,
        0x10,
        0,
        0);

    engine_func_002bdb2c(
        &work->target_list,
        kListType,
        kListTag,
        work->pad_0C,
        1,
        1.0f);

    engine_func_002eb72c(&work->target_list, 0);
}

// DECOMP_FUNC(0x002e06bc, 236)
void btlTargetSelect_Calc(void* task_ctx) {
    auto* const work = static_cast<u8*>(AsdRef_Get(task_ctx));
    ui_func_002bf9f0(work + 0x2c);

    const u32 tag = *reinterpret_cast<const u32*>(work + 0x30);
    const u32 flag = (tag != 0x71) ? 1 : 0;

    auto* const obj0 = *reinterpret_cast<u8**>(work);
    *reinterpret_cast<u32*>(obj0 + 0x120) = flag;

    auto* const obj1 = *reinterpret_cast<u8**>(work + 4);
    *reinterpret_cast<u32*>(obj1 + 0x54) = flag;

    const u8 mode = work[8];
    if (mode == 1) {
        camp_func_003428a4(obj0);
    } else if (mode == 2) {
        f32 val = *reinterpret_cast<f32*>(obj1 + 0x58) + 1.0f;
        *reinterpret_cast<f32*>(obj1 + 0x58) = val;
        if (val >= 30.0f) {
            val -= 30.0f;
            *reinterpret_cast<f32*>(obj1 + 0x58) = val;
        }

        f32 rot = *reinterpret_cast<f32*>(obj1 + 0x5c) + 12.0f;
        *reinterpret_cast<f32*>(obj1 + 0x5c) = rot;
        if (rot > 360.0f) {
            rot -= 360.0f;
            *reinterpret_cast<f32*>(obj1 + 0x5c) = rot;
        }
    }
}

// DECOMP_FUNC(0x002e07a8, 4)
void eventView_DrawUp(void*) {
}

extern "C" {
    void script_vm_func_002bef14();                 // 0x002bef14
    void ui_func_002c3ba8(void* gpu_state);         // 0x002c3ba8
    u32  ui_func_002c5f7c(s32 mode, s32 sub_mode);  // 0x002c5f7c
    void ui_func_002bf460(s32 type, s32 id, s32 sub_id, s32 x, s32 y, s32 flag); // 0x002bf460
    void ui_func_002bf710(f32 alpha);               // 0x002bf710
    extern const u8* g_StaffRollEntryTable;         // 0x00432cc8
    extern u8* g_AsdGpuState;                       // 0x0044ea00
}

// DECOMP_FUNC(0x002e07ac, 296)
void StaffRoll_U_UR_Draw(void*) {
    static constexpr u32 kGpuStackOffset = 0x124C;
    static constexpr u32 kEntryCount = 12;
    static constexpr s32 kPanelType = 2;
    static constexpr s32 kPanelId = 0x34;
    static constexpr s32 kSubIdStep = 1000;
    static constexpr s32 kPanelFlag = 2;

    const u8* const entries = g_StaffRollEntryTable;
    script_vm_func_002bef14();

    ui_func_002c3ba8(g_AsdGpuState);
    const u32 val = ui_func_002c5f7c(1, 0);

    u8* const stack = g_AsdGpuState + kGpuStackOffset;
    u32 count = *reinterpret_cast<u32*>(stack);
    const u32 prev = *reinterpret_cast<const u32*>(stack + 8 + count * 4);
    ++count;
    *reinterpret_cast<u32*>(stack) = count;
    *reinterpret_cast<u32*>(stack + 8 + count * 4) = val;
    if (stack[0x18] != 0 || prev != val) {
        using FlushFn = void (*)(u32);
        reinterpret_cast<FlushFn>(*reinterpret_cast<const uintptr_t*>(stack + 0x1C))(val);
        stack[0x18] = 0;
    }

    for (u32 i = 0; i < kEntryCount; ++i) {
        const u8* const entry = entries + i * 8;
        const s32 x = static_cast<s32>(*reinterpret_cast<const f32*>(entry + 0x08));
        const s32 y = static_cast<s32>(*reinterpret_cast<const f32*>(entry + 0x0C));
        ui_func_002bf460(
            kPanelType,
            kPanelId,
            static_cast<s32>(i * kSubIdStep),
            x,
            y,
            kPanelFlag);
    }

    script_vm_func_002bef14();
    ui_func_002bf710(1.0f);

    u8* const pop_stack = g_AsdGpuState + kGpuStackOffset;
    u32 pop_count = *reinterpret_cast<u32*>(pop_stack);
    const u32 popped = *reinterpret_cast<const u32*>(pop_stack + 8 + pop_count * 4);
    --pop_count;
    *reinterpret_cast<u32*>(pop_stack) = pop_count;
    const u32 top = *reinterpret_cast<const u32*>(pop_stack + 8 + pop_count * 4);
    if (pop_stack[0x18] != 0 || popped != top) {
        using FlushFn = void (*)(u32);
        reinterpret_cast<FlushFn>(*reinterpret_cast<const uintptr_t*>(pop_stack + 0x1C))(top);
        pop_stack[0x18] = 0;
    }
}

// DECOMP_FUNC(0x002e08d4, 544)
extern "C" u32 __h18_lift_002e08d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("tmnlMain_DrawDown");
extern "C" u32 __h18_lift_002e08d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x432ce0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x62u, N, Z, C, V);
    if (C) { goto L_002e0ae0; }
    r7 = 0x44ea00u;
    s[0] = 0x0u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r7);
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
    r6 = 0x0u;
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
    if (Z) { goto L_002e0948; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002e0948:;
    r4 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r4) + ((r1 << 2u));
    _cfg_wr32(r4, r1);
    _cfg_wr32((r3 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_002e0998; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002e0998:;
    r4 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_002e09ec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002e09ec:;
    r4 = 0x0u;
L_002e09f0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd8((r0 + 0x56cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x568u)); }
    if (!Z) { r0 = __h18_call_00281adc(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002e09f0; }
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_002e0a58; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002e0a58:;
    r0 = _cfg_rd32(r7);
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
    if (Z) { goto L_002e0a9c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002e0a9c:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_002e0ae0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002e0ae0:;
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

// DECOMP_FUNC(0x002f4aa4, 76)
void btlTargetSelect_DrawUp(void* task_ctx) {
    auto* const work = static_cast<u8*>(AsdRef_Get(task_ctx));
    const u8 mode = work[8];
    if (mode == 1) {
        ui_func_00342b54(*reinterpret_cast<void**>(work));
    } else if (mode == 2) {
        ui_func_0034946c(*reinterpret_cast<void**>(work + 4));
    }
}

} // namespace smt4::battle
