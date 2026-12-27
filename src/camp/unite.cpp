#include "camp/unite.h"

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


extern "C" u32 __h18_call_002626fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002626fc"); // 0x002626fc
extern "C" u32 __h18_call_002629a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002629a8"); // 0x002629a8
extern "C" u32 __h18_call_00269e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00269e28"); // 0x00269e28
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_003c8de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8de0"); // 0x003c8de0
extern "C" u32 __h18_call_003c8fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8fc8"); // 0x003c8fc8
extern "C" u32 __h18_call_003c9180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9180"); // 0x003c9180
extern "C" u32 __h18_call_003c91dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c91dc"); // 0x003c91dc
extern "C" u32 __h18_call_003c91f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c91f0"); // 0x003c91f0
extern "C" u32 __h18_call_003c9314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9314"); // 0x003c9314
extern "C" u32 __h18_call_003c9328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9328"); // 0x003c9328
extern "C" u32 __h18_call_003c97b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c97b8"); // 0x003c97b8
extern "C" u32 __h18_call_003c996c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c996c"); // 0x003c996c


extern "C" {
    void* AsdMem_Alloc(u32, u32, u32, u32, u32); // 0x002c4b84
    void  btlTalkBustUp_func_002959c4();
    void  script_vm_func_002c0128();
    void  camp_func_002976ac(u32);
}

namespace smt4::camp {

ButtonHelpManager g_ButtonHelpManager = {0, {0, 0, 0}, nullptr}; // 0x0043DA28
SortMenuManager g_SortMenuManager = {0, {0, 0, 0}, nullptr};     // 0x0043DD20

// DECOMP_FUNC(0x0028d974, 736)

// ============================================================================
// Unite: Mido Demon Fusion (Cathedral of Shadows) Engine
// ============================================================================

UniteWork* g_UniteWork = nullptr;

// DECOMP_FUNC(0x002e315c, 344)
void UniteEffect_Init(void* arg) {
    (void)arg;
    auto** const work_slot = reinterpret_cast<u8**>(0x0043DD90);
    u8* work = *work_slot;
    if (work == nullptr) {
        work = reinterpret_cast<u8*>(
            AsdMem_Alloc(0x100, 0x100, 0, 0x958, 1)
        );
        *work_slot = work;
    }
    ui::AsdMem_Zero(work, 0x958);

    using CreateCalc = void* (*)(const char*, u32, u32, u32, void*, void*, void*);
    using CreateDraw = void* (*)(const char*, u32, u32, u32, void*, u32, void*, void*);

    void* const calc_task = reinterpret_cast<CreateCalc>(0x002C5978)(
        "TMD CALC", 2, 0, 0,
        reinterpret_cast<void*>(0x00329DA4),
        nullptr,
        nullptr
    );
    *reinterpret_cast<void**>(work) = calc_task;

    reinterpret_cast<CreateDraw>(0x002C4C00)(
        "TMD DDRAW", 0xE7, 0, 0,
        reinterpret_cast<void*>(0x00330CFC),
        0,
        nullptr,
        calc_task
    );

    reinterpret_cast<CreateDraw>(0x002C4C00)(
        "TMD DDRAW", 0x6F, 0, 0,
        reinterpret_cast<void*>(0x0032B0B4),
        0,
        nullptr,
        calc_task
    );

    btlTalkBustUp_func_002959c4();
    script_vm_func_002c0128();
    camp_func_002976ac(0x25);
}

//
void Unite_DrawAndCalc_Decompiled(void* arg) {
    (void)arg;
    UniteWork* work = g_UniteWork;
    if (work == nullptr || work->state == 0) {
        return;
    }

    // State machine logic
    switch (work->state) {
        case 1: // Fusion formula selection (2-demon, special, search fusion)
            break;
        case 2: // Result preview & skill inheritance picking
            break;
        case 3: // Fusion cutscene & accident roll
            work->state = 4;
            break;
        case 4: // Fusion completed / Demon registered to compendium
            work->state = 0;
            break;
        default:
            break;
    }

    // Stereoscopic rendering pass for Mido Cathedral of Shadows fusion room
    ui::UiGpu_BeginPass(ui::g_AsdGpuState);
    ui::UiGpu_SetViewportParams(1, 0); // Upper screen 3D stage

    auto* layer = reinterpret_cast<u32*>(ui::g_AsdGpuState + 0x124C);
    const u32 old_depth = *layer;
    *layer = old_depth + 1;
    auto* layer_entry = reinterpret_cast<u32*>(ui::g_AsdGpuState + 0x124C + 8);
    layer_entry[*layer] = 1;

    // Draw fusion circle and preview demons
    ui::UiSprite_DrawPanelDirect(2, 0x0E, 0x30, 200, 120, 1);

    if (*layer > 0) {
        *layer = *layer - 1;
    }
}
extern "C" {
    void  func_002c3344(void* slot);                                            // 0x002c3344
    void  func_002c32f8(void* slot, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5,
                        u32 a6, u32 a7, u32 a8, u32 a9, u32 a10);               // 0x002c32f8
    void  func_002bdb2c(void* obj, s32 a1, s32 a2, void* slot, s32 a4, f32 f);  // 0x002bdb2c
    void  func_00262448(void* obj, s32 a1, s32 a2, s32 a3);                     // 0x00262448
    void  func_00296154(void* obj, s32 a1, s32 a2);                             // 0x00296154
    u32   func_002bda1c(u32 a0);                                                // 0x002bda1c
    void  func_002bda10(u32 handle, u32 color);                                 // 0x002bda10
    void  func_002bda00(u32 handle, s32 a1, u32 color, f32 a3);                 // 0x002bda00
    u32   func_002972f8(u32 a0, u32 a1);                                        // 0x002972f8
}

// DECOMP_FUNC(0x0028d974, 736)
void ButtonHelp_Init() {
    static constexpr u32 kStride = 0x8C;
    static constexpr u32 kTargetW = 0x004025A0;

    auto* const mgr = reinterpret_cast<u8*>(0x0043DA28);
    if (static_cast<s8>(mgr[0]) <= 0) {
        auto* work = *reinterpret_cast<u8**>(mgr + 0x04);
        if (work == nullptr) {
            work = static_cast<u8*>(AsdMem_Alloc(0x100, 0x100, 0, sizeof(ButtonHelpWork), 1));
            *reinterpret_cast<u8**>(mgr + 0x04) = work;
        }
        AsdMem_Zero(work, sizeof(ButtonHelpWork));

        void* const calc_task = AsdTask_CreateCalc(
            "ButtonHelp CALC",
            1,
            0,
            0,
            reinterpret_cast<void (*)(void*)>(0x001C0B38),
            0x002108CCu,
            0);
        *reinterpret_cast<void**>(work + 0x00) = calc_task;
        *reinterpret_cast<void**>(work + 0x08) = AsdTask_CreateDraw(
            "ButtonHelp DDRAW",
            0xE6,
            0,
            0,
            reinterpret_cast<void (*)(void*)>(0x002108D0),
            0,
            0,
            calc_task);

        auto* const w2 = *reinterpret_cast<u8**>(mgr + 0x04);
        func_002c3344(w2 + 0x14);
        func_002c32f8(
            w2 + 0x14,
            kTargetW - 0x4A,
            0x30,
            kTargetW - 0x18,
            0x0C,
            kTargetW - 0x0C,
            0x0C,
            0,
            0,
            kTargetW,
            0xA8);

        for (s32 i = 0; i < 6; ++i) {
            u8* const entry = w2 + 0x34 + (i * kStride);
            func_002bdb2c(entry, 0x12, 3, w2 + 0x14, 0x10, 1.0f);
            func_00262448(entry, 0x12, 0x11 + i, 3);
        }

        func_002bdb2c(w2 + 0x37C, 0x12, 0, w2 + 0x14, 0x10, 1.0f);
        func_002bdb2c(w2 + 0x408, 0x12, 1, w2 + 0x14, 0x10, 1.0f);

        auto* const w3 = *reinterpret_cast<u8**>(mgr + 0x04);
        w3[0x4C8] = 0;
        for (s32 i = 0; i < 2; ++i) {
            u8* const entry = w3 + 0x37C + (i * kStride);
            *reinterpret_cast<u16*>(entry + 0x3A) = 2;
            func_00296154(entry, 0x12, 0);
            entry[0x3C] = 1;
            *reinterpret_cast<u32*>(entry + 0x0C) = 0;
            *reinterpret_cast<u32*>(entry + 0x10) = 0;
            *reinterpret_cast<u32*>(entry + 0x14) = 0;
        }

        w2[0x4C5] = 0;
        w2[0x4C6] = 1;
        w2[0x4C4] = 1;
        w2[0x4C7] = 0;

        const u32 h = func_002bda1c(0);
        *reinterpret_cast<u32*>(work + 0x558) = h;
        func_002bda10(h, 0x323232FF);
        func_002bda00(*reinterpret_cast<u32*>(work + 0x558), 0, 0x646464FF, 0.0f);
        *reinterpret_cast<u32*>(work + 0x560) = func_002972f8(
            *reinterpret_cast<const u32*>(mgr + 0x0C),
            *reinterpret_cast<const u32*>(mgr + 0x08));
    }

    mgr[0] = static_cast<u8>(mgr[0] + 1);
}

extern "C" {
    void func_002af854(void* obj, s32 a1, s32 a2);                              // 0x002af854
    void func_002bf030(void* obj, s32 a1);                                      // 0x002bf030
    void func_002bdac0(void* obj, s32 a1, s32 a2);                              // 0x002bdac0
    void func_002c4450(void* obj, s32 a1, s32 a2);                              // 0x002c4450
}

// DECOMP_FUNC(0x0029e63c, 644)
void SortMenu_Init(s32 mode, u32 flag) {
    static constexpr u32 kStride = 0x8C;
    static constexpr u32 kTargetW = 0x00402DAC;

    auto* const mgr = reinterpret_cast<u8*>(0x0043DD20);
    if (static_cast<s8>(mgr[0]) <= 0) {
        auto* work = *reinterpret_cast<u8**>(mgr + 0x04);
        if (work == nullptr) {
            work = static_cast<u8*>(AsdMem_Alloc(0x100, 0x100, 0, sizeof(SortMenuWork), 1));
            *reinterpret_cast<u8**>(mgr + 0x04) = work;
        }
        AsdMem_Zero(work, sizeof(SortMenuWork));

        void* const calc_task = AsdTask_CreateCalc(
            "SORT CALC",
            2,
            0,
            0,
            reinterpret_cast<void (*)(void*)>(0x001A1E7C),
            0,
            0);
        *reinterpret_cast<void**>(work + 0x00) = calc_task;
        *reinterpret_cast<void**>(work + 0x04) = AsdTask_CreateDraw(
            "SORT DDRAW",
            0xE7,
            0,
            0,
            reinterpret_cast<void (*)(void*)>(0x001A25CC),
            0,
            0,
            calc_task);

        auto* const w2 = *reinterpret_cast<u8**>(mgr + 0x04);
        func_002c3344(w2 + 0x08);
        func_002c32f8(
            w2 + 0x08,
            kTargetW - 0x3C,
            0x18,
            kTargetW - 0x24,
            0x24,
            0,
            0,
            0,
            0,
            kTargetW,
            0xA8);

        for (s32 i = 0; i < 0x0D; ++i) {
            u8* const entry = w2 + 0x28 + (i * kStride);
            func_002bdb2c(entry, 0x1E, 0, w2 + 0x08, 1, 1.0f);
            func_002af854(entry, 0, 0);
        }

        func_002bdb2c(w2 + 0x5A0, 0x1E, 0, w2 + 0x08, 1, 1.0f);
        func_002bf030(w2 + 0x5A0, 0);

        u8* const entry_a = w2 + 0x62C;
        func_002bdb2c(entry_a, 0x1E, 0, w2 + 0x08, 1, 1.0f);
        func_002bdac0(entry_a, 0, 0);

        u8* const entry_b = w2 + 0x6B8;
        func_002bdb2c(entry_b, 0x1E, 0, w2 + 0x08, 1, 1.0f);
        func_002bf030(entry_b, 1);

        func_002c4450(w2 + 0x76C, 0x1A, -1);
        *reinterpret_cast<u32*>(w2 + 0x744) = 0;
        w2[0x74D] = 1;
        work[0x74E] = static_cast<u8>(flag);
        *reinterpret_cast<s32*>(work + 0x750) = mode;
    }

    mgr[0] = static_cast<u8>(mgr[0] + 1);
}

extern "C" {
    void* engine_func_002c54f0(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);   // 0x002c54f0
    u8*   func_002b9364(u32 demon_id);                                          // 0x002b9364
    u32   func_0026a904(u32 skill_id);                                          // 0x0026a904
    const u8* func_002840b8(u32 skill_id);                                      // 0x002840b8
    s32   func_002992d8(u32 val, s32 mapped);                                   // 0x002992d8
    void  func_002b7f0a(void* base, s32 count, s32 size, u32 comparator);       // 0x002b7f0a
    s32   func_00205404(u16* out, u8* demon, const u32* entry, const u16* idp); // 0x00205404
    const u8* func_0029ec14(u32 skill_id);                                      // 0x0029ec14
    s32   func_002ae3f0(u32 skill_id);                                          // 0x002ae3f0
    s32   func_0026a86c(const u8* info);                                        // 0x0026a86c
    void  func_001df7d0(void* ctx);                                             // 0x001df7d0
    void  func_001cfed0(void* ctx);                                             // 0x001cfed0
    s32   func_001d00f8(void* ctx);                                             // 0x001d00f8
    void  engine_func_002c5ff4(void* dst, const void* src, u32 size);           // 0x002c5ff4
    void  AsdMem_Free(void* ptr);                                               // 0x002c4360
}

namespace {
struct UniteSkillFilterCtx {
    u32 vtable;        // +0x00 (sp+0x58)
    u16* arr0;         // +0x04 (sp+0x5C)
    s32 count0;        // +0x08 (sp+0x60)
    u16* arr1;         // +0x0C (sp+0x64)
    s32 count1;        // +0x10 (sp+0x68)
    u16* arr2;         // +0x14 (sp+0x6C)
    s32 count2;        // +0x18 (sp+0x70)
    u16* arr3;         // +0x1C (sp+0x74)
    s32 count3;        // +0x20 (sp+0x78)
    u16* arr4;         // +0x24 (sp+0x7C)
    s32 count4;        // +0x28 (sp+0x80)
    u8 best_affinity;  // +0x2C (sp+0x84)
    u8 pad_2d[3];      // +0x2D..+0x2F
    u32 counts[22];    // +0x30..+0x87 (sp+0x88..sp+0xDF)
};
} // namespace

// DECOMP_FUNC(0x0029b3cc, 1676)
void Unite_Init(void* r0, void* r1, s32 r2, void* r3) {
    static constexpr u32 kVtable = 0x00420430;
    static constexpr u32 kComparator1 = 0x002C6C54;
    static constexpr u32 kComparator2 = 0x002DCA40;

    auto* const skills = static_cast<u16*>(r0);
    const s32 skill_count = static_cast<s32>(reinterpret_cast<intptr_t>(r1));
    const auto* const demon_entry = reinterpret_cast<const u32*>(
        static_cast<uintptr_t>(static_cast<u32>(r2)));
    const auto* const demon_id_ptr = static_cast<const u16*>(r3);

    UniteSkillFilterCtx ctx{};
    ctx.vtable = kVtable;
    AsdMem_Zero(ctx.counts, sizeof(ctx.counts));

    u32 demon_id = 0;
    if (demon_entry != nullptr) {
        demon_id = ((demon_entry[1] << 15) | (demon_entry[0] >> 17)) >> 17;
    } else if (demon_id_ptr != nullptr) {
        demon_id = *demon_id_ptr;
    }

    const u32 buf_bytes = static_cast<u32>(skill_count) << 1;
    ctx.arr0 = static_cast<u16*>(engine_func_002c54f0(0x100, 0x100, 0, buf_bytes, 1));
    ctx.arr1 = static_cast<u16*>(engine_func_002c54f0(0x100, 0x100, 0, buf_bytes, 1));
    ctx.arr4 = static_cast<u16*>(engine_func_002c54f0(0x100, 0x100, 0, buf_bytes, 1));

    u8* const demon = func_002b9364(demon_id);
    u32 cat_counts[7] = {};
    for (s32 i = 0; i < 8; ++i) {
        const u16 sk = *reinterpret_cast<const u16*>(demon + 0x3C + i * 2);
        if (sk != 0) {
            ++cat_counts[func_0026a904(sk)];
        }
    }

    u32 best_val = cat_counts[0];
    for (s32 i = 1; i < 7; ++i) {
        if (cat_counts[i] > best_val) {
            ctx.best_affinity = static_cast<u8>(i);
            best_val = cat_counts[i];
        }
    }
    if (ctx.best_affinity == 6) {
        ctx.best_affinity = 0;
    }

    for (s32 i = 0; i < skill_count; ++i) {
        const u16 s = skills[i];
        bool innate_match = false;
        for (s32 j = 0; j < 8; ++j) {
            if (*reinterpret_cast<const u16*>(demon + 0x4E + j * 4) == s) {
                ctx.arr4[ctx.count4++] = s;
                innate_match = true;
                break;
            }
        }
        if (innate_match) {
            continue;
        }

        const u8* const info = func_002840b8(s);
        if (info != nullptr) {
            const u32 flags = *reinterpret_cast<const u32*>(info + 0x38);
            if (((flags << 21) >> 27) == 5) {
                const u32 sub = (flags << 12) >> 28;
                if (sub == 5 || sub == 6) {
                    ctx.arr1[ctx.count1++] = s;
                    continue;
                }
                if (sub >= 1 && sub <= 4) {
                    s32 mapped = 0;
                    if (sub == 1) {
                        mapped = 5;
                    } else if (sub == 2) {
                        mapped = 1;
                    } else if (sub == 3) {
                        mapped = 3;
                    } else {
                        mapped = 4;
                    }
                    const u16 val = *reinterpret_cast<const u16*>(
                        demon + 0x6C + ((flags & 0xF800) >> 10));
                    if (func_002992d8(val >> 10, mapped) == 0) {
                        ctx.arr4[ctx.count4++] = s;
                        continue;
                    }
                }
            }
        }

        ctx.arr0[ctx.count0++] = s;
    }

    func_002b7f0a(ctx.arr1, ctx.count1, 2, kComparator1);
    func_002b7f0a(ctx.arr4, ctx.count4, 2, kComparator2);

    ctx.count2 = func_00205404(nullptr, demon, demon_entry, demon_id_ptr);
    ctx.arr2 = static_cast<u16*>(
        engine_func_002c54f0(0x100, 0x100, 0, static_cast<u32>(ctx.count2) << 1, 1));
    func_00205404(ctx.arr2, demon, demon_entry, demon_id_ptr);

    for (s32 i = 0; i < ctx.count2; ++i) {
        const u8 idx = func_0029ec14(ctx.arr2[i])[2];
        ++ctx.counts[idx];
    }

    ctx.arr3 = static_cast<u16*>(engine_func_002c54f0(0x100, 0x100, 0, buf_bytes, 1));
    ctx.count3 = 0;

    bool promoted = false;
    for (s32 i = 0; i < ctx.count1 && !promoted; ++i) {
        const u16 sk = ctx.arr1[i];
        if (sk == 0) {
            continue;
        }
        const u8* const info = func_002840b8(sk);
        for (s32 j = 0; j < 8; ++j) {
            const u16 dsk = *reinterpret_cast<const u16*>(demon + 0x3C + j * 2);
            if (dsk != 0 && func_002ae3f0(dsk) != 0 && func_0026a86c(info) != 0) {
                ctx.arr3[ctx.count3++] = sk;
                ctx.arr1[i] = 0;
                promoted = true;
                break;
            }
        }
    }

    func_001df7d0(&ctx);
    func_001cfed0(&ctx);
    func_001d00f8(&ctx);
    func_001df7d0(&ctx);
    func_001cfed0(&ctx);
    while (func_001d00f8(&ctx) != 0) {
    }

    for (s32 i = 0; i < ctx.count1; ++i) {
        if (ctx.arr1[i] != 0) {
            ctx.arr3[ctx.count3++] = ctx.arr1[i];
            ctx.arr1[i] = 0;
        }
    }
    for (s32 i = 0; i < ctx.count4; ++i) {
        if (ctx.arr4[i] != 0) {
            ctx.arr3[ctx.count3++] = ctx.arr4[i];
            ctx.arr4[i] = 0;
        }
    }

    engine_func_002c5ff4(skills, ctx.arr3, buf_bytes);

    ctx.vtable = kVtable;
    if (ctx.arr0 != nullptr) {
        AsdMem_Free(ctx.arr0);
        ctx.arr0 = nullptr;
    }
    if (ctx.arr1 != nullptr) {
        AsdMem_Free(ctx.arr1);
        ctx.arr1 = nullptr;
    }
    if (ctx.arr2 != nullptr) {
        AsdMem_Free(ctx.arr2);
        ctx.arr2 = nullptr;
    }
    if (ctx.arr3 != nullptr) {
        AsdMem_Free(ctx.arr3);
        ctx.arr3 = nullptr;
    }
    if (ctx.arr4 != nullptr) {
        AsdMem_Free(ctx.arr4);
        ctx.arr4 = nullptr;
    }
}

extern "C" {
    void  func_0030f5ec(s32 a0);                                                // 0x0030f5ec
    void* AsdMemory_func_002c23f8(u32 size);                                    // 0x002c23f8
    void* func_003c9ebc(void* p);                                               // 0x003c9ebc
    u32   func_0029b18c();                                                      // 0x0029b18c
    void* engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); // 0x002c34a4
    void  func_002bcf34(void* obj, void* buf, u32 size);                        // 0x002bcf34
    u32   func_002bce50(void* dst, const void* desc, u32 cb, void* arg,
                        u32 end, u32 a5, s32 a6, u32 a7);                       // 0x002bce50
    void  func_002c5468(u32 handle);                                            // 0x002c5468
    s32   func_002c0ba8(u32 id);                                                // 0x002c0ba8
    u8*   func_002a0fac();                                                      // 0x002a0fac
    void  func_002a043c();                                                      // 0x002a043c
    u8*   func_002a89e4(s32 idx);                                               // 0x002a89e4
    s32   func_0029ee4c(u8* demon, s32 flag);                                   // 0x0029ee4c
    void  func_002976ac(s32 id);                                                // 0x002976ac
    u32   func_002c5e2c(const char* path);                                      // 0x002c5e2c
    s32   func_002a0dd4();                                                      // 0x002a0dd4
    s32   func_002b8adc();                                                      // 0x002b8adc
    void  func_00294ad8(s32 a0, s32 a1, s32 a2, s32 a3,
                        f32 s0, f32 s1, f32 s2, f32 s3, f32 s4,
                        f32 s5, f32 s6, f32 s7, f32 s8,
                        u32 st0, u32 st1, u32 st2, u32 st3,
                        u32 st4, u32 st5, u32 st6, u32 st7);                    // 0x00294ad8
    u32   func_00263e48(const char* path);                                      // 0x00263e48
    void  func_002950bc(s32 a0);                                                // 0x002950bc
    u32   func_0029a2d0(const char* path, s32 a1);                              // 0x0029a2d0
    u32   func_00290a4c();                                                      // 0x00290a4c
}

// DECOMP_FUNC(0x001f2f58, 1704)
void Unite_Setup(void*) {
    static constexpr u32 kWorkSize = 0x95F8;
    static constexpr u32 kTargetW = 0x004031D0;

    auto** const mgr_slot = reinterpret_cast<u8**>(0x0043DD68);
    u8* work = *mgr_slot;
    if (work == nullptr) {
        work = static_cast<u8*>(AsdMem_Alloc(0x100, 0x100, 0, kWorkSize, 1));
        *mgr_slot = work;
    }
    AsdMem_Zero(work, kWorkSize);
    *reinterpret_cast<s32*>(work + 0x9460) = -1;
    func_0030f5ec(0);

    void* const calc_task = AsdTask_CreateCalc(
        "Unite Calc",
        2,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x0017FE9C),
        0,
        0);
    *reinterpret_cast<void**>(work + 0x3F8) = calc_task;
    AsdTask_CreateDraw(
        "Unite DDraw",
        0xE6,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x001ADC98),
        0,
        0,
        calc_task);

    void* p0 = AsdMemory_func_002c23f8(0x180);
    if (p0 != nullptr) {
        p0 = func_003c9ebc(p0);
    }
    *reinterpret_cast<void**>(work + 0x00) = p0;
    *reinterpret_cast<u32*>(work + 0x9464) = func_0029b18c();
    work[0x95E0] = 0;

    void* const buf = engine_func_002c34a4(0x100, 0x100, 0, 0x1000, 0x1000, 1);
    *reinterpret_cast<void**>(work + 0x95F0) = buf;
    auto* const obj18 = static_cast<u8*>(AsdMemory_func_002c23f8(0x18));
    if (obj18 != nullptr) {
        *reinterpret_cast<u32*>(obj18 + 0x00) = 0;
        *reinterpret_cast<u32*>(obj18 + 0x04) = 0;
        *reinterpret_cast<u32*>(obj18 + 0x08) = 0;
        *reinterpret_cast<u32*>(obj18 + 0x0C) = 0;
        obj18[0x10] = 0;
    }
    *reinterpret_cast<u8**>(work + 0x95E4) = obj18;
    func_002bcf34(obj18, buf, 0x1000);

    u8* cb_arg = work;
    const u32 desc[4] = {4, 0x003F70D0, 0x003F7218, 0x003F7194};
    const u32 end_addr = *reinterpret_cast<const u32*>(obj18 + 0x08) +
                         *reinterpret_cast<const u32*>(obj18 + 0x0C);
    const u32 handle = func_002bce50(
        work + 0x95E8, desc, 0x001DE238, &cb_arg, end_addr, 0x11, -2, 0);
    if ((handle & 0x07E00000) != 0x00600000 && static_cast<s32>(handle) < 0) {
        func_002c5468(handle);
    }

    if (func_002c0ba8(0x418) == 0) {
        u8* const st = func_002a0fac();
        *reinterpret_cast<s16*>(st + 0x1C) = -1;
        *reinterpret_cast<s16*>(st + 0x1E) = -1;
        *reinterpret_cast<s16*>(st + 0x20) = 0;
        *reinterpret_cast<s16*>(st + 0x22) = 0;
        *reinterpret_cast<s16*>(st + 0x24) = 0;
        *reinterpret_cast<s16*>(st + 0x26) = 0;
        *reinterpret_cast<s16*>(st + 0x28) = 0;
        *reinterpret_cast<s16*>(st + 0x2A) = -1;
        st[0x2F] = 0;
        st[0x30] = 0;
        st[0x31] = 0xFF;
        st[0x32] = 0;
        st[0x33] = 0;
        func_002a043c();
    }

    u8* const st2 = func_002a0fac();
    if (*reinterpret_cast<const s16*>(st2 + 0x1C) >= 0) {
        const u16 id0 = *reinterpret_cast<const u16*>(st2 + 0x20);
        if (id0 == 0) {
            *reinterpret_cast<s16*>(st2 + 0x1C) = -1;
        } else {
            u8* const d = func_002a89e4(*reinterpret_cast<const s16*>(st2 + 0x1C));
            if (*reinterpret_cast<const u16*>(d + 0x46) != id0 ||
                func_0029ee4c(d, 0x0A) != 0 ||
                func_0029ee4c(d, 2) != 0) {
                *reinterpret_cast<s16*>(st2 + 0x1C) = -1;
                *reinterpret_cast<u16*>(st2 + 0x20) = 0;
            }
        }
    }
    if (*reinterpret_cast<const s16*>(st2 + 0x1E) >= 0) {
        const u16 id1 = *reinterpret_cast<const u16*>(st2 + 0x22);
        if (id1 == 0) {
            *reinterpret_cast<s16*>(st2 + 0x1E) = -1;
        } else {
            u8* const d = func_002a89e4(*reinterpret_cast<const s16*>(st2 + 0x1E));
            if (*reinterpret_cast<const u16*>(d + 0x46) != id1) {
                *reinterpret_cast<s16*>(st2 + 0x1E) = -1;
                *reinterpret_cast<u16*>(st2 + 0x22) = 0;
            }
        }
    }

    func_002c4450(work + 0x438, 0x80, -1);
    func_002a043c();

    func_002c3344(work + 0x04);
    func_002c32f8(
        work + 0x04,
        kTargetW - 0x90,
        0x54,
        kTargetW - 0x3C,
        0x3C,
        0,
        0,
        0,
        0,
        kTargetW,
        0x16C);

    func_002bdb2c(work + 0x24, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bf030(work + 0x24, 0);

    func_002bdb2c(work + 0xB0, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bdac0(work + 0xB0, 0, 0);

    func_002bdb2c(work + 0x13C, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bf030(work + 0x13C, 1);

    func_002bdb2c(work + 0x1C8, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bdac0(work + 0x1C8, 1, 0);

    func_002bdb2c(work + 0x254, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bdac0(work + 0x254, 5, 0);

    func_002bdb2c(work + 0x2E0, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bf030(work + 0x2E0, 2);

    func_002bdb2c(work + 0x36C, 0x24, 0, work + 0x04, 1, 1.0f);
    func_002bf030(work + 0x36C, 3);

    func_002976ac(0x24);
    func_002976ac(0x22);
    *reinterpret_cast<s32*>(work + 0x434) = -1;
    *reinterpret_cast<s32*>(work + 0x478) = -1;
    *reinterpret_cast<u32*>(work + 0x424) = func_002c5e2c("unite/unite.mbm");
    *reinterpret_cast<u32*>(work + 0x428) = func_002c5e2c("unite/unite.bf");
    *reinterpret_cast<u32*>(work + 0x42C) = func_002972f8(
        *reinterpret_cast<const u32*>(work + 0x428),
        *reinterpret_cast<const u32*>(work + 0x424));

    if (func_002a0dd4() != 0 || func_002b8adc() != 0) {
        func_00294ad8(
            0, 0, 0, 0,
            0.0f, -1.0f, -565.0f, 1335.0f, 0.0f,
            -100.0f, 1500.0f, 1500.0f, 100.0f,
            0, 0, 0xFF, 0, 0, 0xFF, 0, 0);
    }

    *reinterpret_cast<u32*>(work + 0x95D0) = func_00263e48("camp/jakyou_all.bccam");
    func_002950bc(1);
    *reinterpret_cast<u32*>(work + 0x95C8) = func_0029a2d0("camp/jakyou_all.bam", 7);
    *reinterpret_cast<u32*>(work + 0x95CC) = func_0029a2d0("camp/jakyou_all_mido.bam", 7);
    *reinterpret_cast<u32*>(work + 0x95D8) = 0;
    *reinterpret_cast<u32*>(work + 0x95DC) = 0;
    *reinterpret_cast<u32*>(work + 0x41C) = func_00290a4c();
}

// DECOMP_FUNC(0x001de238, 5020)


//
extern "C" u32 __h18_lift_001de238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Unite_DrawAndCalc");
extern "C" u32 __h18_lift_001de238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    sp = (sp) - (0xacu);
    r4 = r0;
    r0 = (r0) + (0x9500u);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = (r4) + (0x9400u);
    r0 = (r0) + (0x64u);
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x390u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x1b0u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x214u);
    _cfg_wr32((sp + 0x60u), r0);
    r0 = (r4) + (0x6200u);
    _cfg_wr32((sp + 0x84u), r0);
    r0 = (r4) + (0x9400u);
    _cfg_wr32((sp + 0x74u), r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x460u);
    _cfg_wr32((sp + 0x78u), r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x450u);
    _cfg_wr32((sp + 0x88u), r0);
    r0 = (r4) + (0x6000u);
    r0 = (r0) + (0x670u);
    _cfg_wr32((sp + 0x68u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1b4u);
    _cfg_wr32((sp + 0x70u), r0);
L_001de2bc:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001df594; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x400u));
    r1 = (r1) + (0x1cu);
    _cfg_wr32((sp + 0x58u), r1);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_001de2f4; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_001df57c; }
L_001de2f4:;
    r0 = _cfg_rd32((sp + 0x74u));
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df57c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_003c9180(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x400u));
    r0 = 0x12cu;
    _cfg_wr32((r4 + 0x5b0u), r0);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001de4e8; }
    r0 = _cfg_rd32((sp + 0x58u));
    r3 = (~(0x0u));
    r2 = _cfg_rd16s(r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { r1 = 0x1u; }
    if (N != V) { r2 = (~(0x0u)); }
    if (N != V) { r1 = 0x0u; }
    r0 = __h18_call_003c8fc8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r3 = (~(0x0u));
    r2 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { r1 = 0x1u; }
    if (N != V) { r2 = (~(0x0u)); }
    if (N != V) { r1 = 0x0u; }
    r0 = __h18_call_003c9314(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((sp + 0x58u)); }
    if (Z || (N != V)) { r2 = 0x0u; }
    if (!Z && (N == V)) { r1 = 0x1u; }
    if (Z || (N != V)) { r1 = r2; }
    if (!Z && (N == V)) { r2 = _cfg_rd16((r0 + 0x8u)); }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_003c91dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r2 = _cfg_rd16((r0 + 0xau));
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = r2; }
    r0 = __h18_call_003c8de0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001de3d8; }
    r1 = 0x40333cu;
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = _cfg_rd32(r4);
    r2 = ((r1) & 0xFFFFu);
    r1 = 0x1u;
    goto L_001de3e4;
L_001de3d8:;
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
L_001de3e4:;
    r0 = __h18_call_003c996c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { r1 = 0x1u; }
    _cfg_wr8((r0 + 0x142u), r1);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (!Z && (N == V)) { r1 = 0x1u; }
    if (Z || (N != V)) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x17cu), r1);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (!Z && (N == V)) { r1 = 0x1u; }
    if (Z || (N != V)) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x17du), r1);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd16s((r0 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001de480; }
    r0 = _cfg_rd32((sp + 0x58u));
    r1 = _cfg_rd16((r0 + 0xeu));
    r0 = _cfg_rd16(sp);
    r2 = (r0) & (0xfc00u);
    r0 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r2);
    r0 = (r0) & ~(0xfc00u);
    r0 = (r0) | (0x1400u);
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd32(r4);
    r2 = sp;
    r1 = 0x1u;
    goto L_001de48c;
L_001de480:;
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
L_001de48c:;
    r0 = __h18_call_003c9328(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001de4d4; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x90u), r0);
    _cfg_wr32((sp + 0x94u), r0);
    _cfg_wr32((sp + 0x98u), r0);
    _cfg_wr32((sp + 0x9cu), r0);
    r0 = _cfg_rd32((sp + 0x58u));
    r3 = (sp) + (0x90u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = _cfg_rd16((r0 + 0xcu));
    _cfg_wr16((sp + 0x90u), r0);
    r0 = _cfg_rd32(r4);
    goto L_001de4e4;
L_001de4d4:;
    r3 = 0x0u;
    r0 = _cfg_rd32(r4);
    r2 = r3;
    r1 = r3;
L_001de4e4:;
    r0 = __h18_call_003c91f0(r0, r1, r2, r3);
L_001de4e8:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001de59c; }
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x17du), r1);
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x142u), r1);
    r3 = (~(0x0u));
    r0 = _cfg_rd32(r4);
    r2 = r3;
    r1 = 0x0u;
    r0 = __h18_call_003c8fc8(r0, r1, r2, r3);
    r3 = (~(0x0u));
    r0 = _cfg_rd32(r4);
    r2 = r3;
    r1 = 0x0u;
    r0 = __h18_call_003c9314(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
    r0 = __h18_call_003c91dc(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
    r0 = __h18_call_003c8de0(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
    r0 = __h18_call_003c996c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x17cu), r1);
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
    r0 = __h18_call_003c9328(r0, r1, r2, r3);
    r3 = 0x0u;
    r0 = _cfg_rd32(r4);
    r2 = r3;
    r1 = r3;
    r0 = __h18_call_003c91f0(r0, r1, r2, r3);
    r0 = 0x7d0u;
    _cfg_wr32((r4 + 0x5b0u), r0);
L_001de59c:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x5b4u), r5);
    r0 = _cfg_rd32((sp + 0x68u));
    r1 = 0x3e80u;
    _cfg_wr32(r0, r5);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5b8u), r5);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8((r0 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x400u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001de640; }
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001de9b0; }
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r9, N, Z, C, V);
    if (N != V) { r9 = r1; }
    r8 = (r9) - (0xau);
    (void)_cfg_sub_f(r8, 0x4cu, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x4cu; }
    if (!Z && (N == V)) { goto L_001de618; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (N != V) { r8 = 0x1u; }
    if (N != V) { r9 = 0xbu; }
L_001de618:;
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd16s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001de950; }
    goto L_001de7fc;
L_001de640:;
    r8 = 0x0u;
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001ded48; }
L_001de654:;
    r0 = (r4) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001ded48; }
    r6 = (r8) + (0x1u);
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001de7e4; }
L_001de678:;
    r0 = (r4) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001de7e4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = r0;
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001de7e4; }
    r1 = 0xau;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001de7d0; }
    r1 = 0xau;
    r0 = r7;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001de7d0; }
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001de7d0; }
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001de7d0; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00269e28(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = (r5) + (0x34u);
    r1 = 0x0u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = (r7) + (0x34u);
    r1 = 0x1u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = (r4) + ((r0 << 3u));
    r2 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r2 + 0x390u));
    r0 = _cfg_rd32((r2 + 0x394u));
    r1 = (r1) & ~(0xc0000000u);
    r1 = (r1) | (0x40000000u);
    _cfg_wr32((r2 + 0x390u), r1);
    r2 = _cfg_rd32((sp + 0x70u));
    r0 = (r0) & ~(0x3u);
    r0 = (r0) | (0x1u);
    r2 = _cfg_rd32(r2);
    r2 = (r4) + ((r2 << 3u));
    r2 = (r2) + (0x1000u);
    _cfg_wr32((r2 + 0x390u), r1);
    r2 = (r2 + 0x390u);
    _cfg_wr32((r2 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x70u));
    r2 = _cfg_rd16((r7 + 0x46u));
    r1 = _cfg_rd16((r5 + 0x46u));
    r0 = _cfg_rd32(r0);
    r0 = (r4) + ((r0 << 3u));
    r3 = (r0) + (0x1000u);
    r0 = _cfg_rd32(r4);
    r3 = (r3) + (0x390u);
    r0 = __h18_call_002626fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001de7d0; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x70u));
    _cfg_wr32(r0, r1);
L_001de7d0:;
    r6 = (r6) + (0x1u);
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001de678; }
L_001de7e4:;
    r8 = (r8) + (0x1u);
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001de654; }
    goto L_001ded48;
L_001de7fc:;
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r10 = (sp) + (0x24u); }
    if (!Z) { goto L_001de950; }
L_001de818:;
    r0 = (r4) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001de950; }
    r0 = r5;
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001de940; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00269e28(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = (r6) + (0x34u);
    r1 = 0x0u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x390u));
    r1 = (r1) & ~(0xc0000000u);
    r1 = (r1) | (0x40000000u);
    _cfg_wr32((r0 + 0x390u), r1);
    r0 = r5;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_001de8b0; }
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001de8b0; }
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001de978; }
L_001de8b0:;
    r1 = (sp) + (0x24u);
    r0 = r5;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001de8dc; }
    r0 = _cfg_rd16((sp + 0x24u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    if (N != V) { goto L_001de940; }
L_001de8dc:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r2 = (r10) + (0x1cu);
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x394u));
    r1 = (r1) | (0x3u);
    _cfg_wr32((r0 + 0x394u), r1);
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
L_001de904:;
    r2 = _cfg_rd32((r4 + 0x5b4u));
    r1 = _cfg_rd16((r6 + 0x46u));
    r0 = _cfg_rd32(r4);
    r2 = (r4) + ((r2 << 3u));
    r3 = (r2) + (0x1000u);
    r3 = (r3) + (0x390u);
    r2 = r5;
    r0 = __h18_call_002626fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001de940; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = _cfg_rd32((sp + 0x70u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
L_001de940:;
    r0 = (r5) + (0x1u);
    r5 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r5, 0x4b0u, N, Z, C, V);
    if (!C || Z) { goto L_001de818; }
L_001de950:;
    r0 = _cfg_rd32((r4 + 0x5bcu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_001ded48; }
L_001de95c:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5bcu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N != V) { goto L_001de95c; }
    goto L_001ded48;
L_001de978:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r2 = (r7) + (0x34u);
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x394u));
    r1 = (r1) & ~(0x3u);
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x394u), r1);
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001de904;
L_001de9b0:;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd8((r0 + 0x118u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x7d0u; }
    if (!Z) { _cfg_wr32((r4 + 0x5b0u), r0); }
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x7d0u; }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x5b0u), r0); }
    r0 = 0x43dd68u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r8 = (r0) + (0x1cu);
    r1 = 0x6d9u;
    r0 = (0x1de9f4u) + (0x39cu);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0xa00u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(sp);
    r0 = __h18_call_003c97b8(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x9464u;
    r1 = _cfg_rd32((r0 + r5));
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { _cfg_wr32((sp + 0x4u), r1); }
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) - (0xau);
    (void)_cfg_sub_f(r0, 0x4cu, N, Z, C, V);
    _cfg_wr32((sp + 0x90u), r0);
    if (!Z && (N == V)) { r0 = 0x4cu; }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x90u), r0); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (N == V) { goto L_001dea74; }
    r0 = 0x1u;
    _cfg_wr32((sp + 0x90u), r0);
    r0 = 0xbu;
    _cfg_wr32((sp + 0x4u), r0);
L_001dea74:;
    r0 = 0x0u;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z || (N != V)) { goto L_001ded1c; }
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x1b8u);
    _cfg_wr32((sp + 0x9cu), r0);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x1b4u);
    r7 = (r5) + (0x9400u);
    _cfg_wr32((sp + 0xa0u), r0);
L_001deaa0:;
    r0 = (r5) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001ded1c; }
    r1 = _cfg_rd8((r7 + 0x50u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ded1c; }
    r2 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(sp);
    r1 = (r1) + ((r2 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = r1;
    _cfg_wr32((sp + 0x14u), r1);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xcu));
    r11 = r0;
    r6 = (r1) + (0x1u);
    (void)_cfg_sub_f(r10, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_001decf8; }
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 3u));
    _cfg_wr32((sp + 0xa4u), r1);
L_001deafc:;
    r0 = (r5) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_001decf8; }
    r1 = _cfg_rd8((r7 + 0x50u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001decf8; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00269e28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001deb5c; }
    r1 = 0xau;
    r0 = r11;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001deb5c; }
    r1 = 0x2u;
    r0 = r11;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001debf4; }
L_001deb5c:;
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0xa4u));
    r2 = _cfg_rd8s((r8 + 0x17u));
    r1 = (r0) + ((r3 << 2u));
    r1 = (r1) + (0xc000u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (0x170u);
    if (Z || (N != V)) { goto L_001deb98; }
    r0 = _cfg_rd16(r1);
    r2 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { r2 = _cfg_rd32((sp + 0x4u)); }
    if (N == V) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (N != V) { goto L_001decec; }
L_001deb98:;
    r2 = (r1) + (0x1cu);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5b4u));
    r1 = (r5) + ((r1 << 3u));
    r1 = (r1) + (0x1000u);
    r2 = _cfg_rd32((r1 + 0x390u));
    r2 = (r2) | (0xc0000000u);
L_001debbc:;
    _cfg_wr32((r1 + 0x390u), r2);
    r1 = _cfg_rd32(sp);
    r1 = (r1) + ((r6 << 1u));
    r9 = _cfg_rd16(r1);
    r0 = r9;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x20u), r0);
    if (Z) { goto L_001dec38; }
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dec20; }
    goto L_001dec38;
L_001debf4:;
    r0 = _cfg_rd32(r5);
    r2 = (r11) + (0x34u);
    r1 = 0x0u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5b4u));
    r1 = (r5) + ((r1 << 3u));
    r1 = (r1) + (0x1000u);
    r2 = _cfg_rd32((r1 + 0x390u));
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
    goto L_001debbc;
L_001dec20:;
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = 0x2u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dedc8; }
L_001dec38:;
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r2 = (r9) + ((r9 << 2u));
    r2 = (r2) + ((r9 << 3u));
    r1 = _cfg_rd8s((r8 + 0x17u));
    r0 = (r0) + ((r2 << 2u));
    r0 = (r0) + (0xc000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x170u);
    if (Z || (N != V)) { goto L_001dec78; }
    r1 = _cfg_rd16(r0);
    r2 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { r2 = _cfg_rd32((sp + 0x4u)); }
    if (N == V) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (N != V) { goto L_001decec; }
L_001dec78:;
    r3 = _cfg_rd32(r5);
    r2 = (r0) + (0x1cu);
    r1 = 0x1u;
    r0 = r3;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5b4u));
    r1 = (r5) + ((r1 << 3u));
    r1 = (r1) + (0x1000u);
    r0 = r1;
    s[0] = _cfg_rd32((r1 + 0x390u));
    r1 = _cfg_rd32((r1 + 0x394u));
    _cfg_wr32((r0 + 0x390u), s[0]);
    r1 = (r1) | (0x3u);
    _cfg_wr32((r0 + 0x394u), r1);
L_001decb0:;
    r1 = _cfg_rd32((r5 + 0x5b4u));
    r0 = _cfg_rd32(r5);
    r2 = r9;
    r1 = (r5) + ((r1 << 3u));
    r3 = (r1) + (0x1000u);
    r1 = _cfg_rd32((sp + 0x14u));
    r3 = (r3) + (0x390u);
    r0 = __h18_call_002626fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001decec; }
    r1 = _cfg_rd32((r5 + 0x5b4u));
    r0 = _cfg_rd32((sp + 0xa0u));
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
L_001decec:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r10, N, Z, C, V);
    if (N != V) { goto L_001deafc; }
L_001decf8:;
    r1 = _cfg_rd32((r5 + 0x5b8u));
    r0 = _cfg_rd32((sp + 0x9cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (N != V) { goto L_001deaa0; }
L_001ded1c:;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5bcu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_001ded48; }
L_001ded30:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5bcu));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N != V) { goto L_001ded30; }
L_001ded48:;
    r0 = _cfg_rd32((sp + 0x74u));
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df57c; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = _cfg_rd32((r4 + 0x5b0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_001deef0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001deef0; }
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001dee04; }
    goto L_001deef0;
L_001dedc8:;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32(r5);
    r2 = (r1) + (0x34u);
    r1 = 0x1u;
    r0 = __h18_call_002629a8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5b4u));
    r1 = (r5) + ((r1 << 3u));
    r2 = (r1) + (0x1000u);
    r1 = _cfg_rd32((r2 + 0x394u));
    s[0] = _cfg_rd32((r2 + 0x390u));
    r1 = (r1) & ~(0x3u);
    r1 = (r1) | (0x1u);
    _cfg_wr32((r2 + 0x390u), s[0]);
    _cfg_wr32((r2 + 0x394u), r1);
    goto L_001decb0;
L_001dee04:;
    r1 = 0x894u;
    r6 = 0x0u;
    r0 = (0x1dee14u) - (0x84u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0x100u;
    r2 = 0x0u;
    r3 = (r0 << 3u);
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((sp + 0x70u));
    r5 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001deeb4; }
L_001dee4c:;
    r7 = (r4) + ((r5 << 3u));
    r1 = (r7) + (0x1000u);
    r1 = (r1) + (0x390u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x76u));
    r0 = _cfg_rd8((r8 + 0x3u));
    r1 = (r1) - (0xau);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001deea4; }
    r1 = (r7) + (0x1000u);
    r1 = (r1) + (0x390u);
    r0 = (r9) + ((r6 << 3u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r6 = (r6) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_001deea4:;
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001dee4c; }
L_001deeb4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r9; }
    if (!Z) { r1 = 0x0u; }
    _cfg_wr32((r4 + 0x5b4u), r6);
    if (Z) { goto L_001deee8; }
L_001deec8:;
    r2 = (r4) + ((r1 << 3u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r0 = _b + 8u;
    }
    r2 = (r2) + (0x1000u);
    r2 = (r2) + (0x390u);
    r6 = _cfg_sub_f(r6, 0x1u, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_001deec8; }
L_001deee8:;
    r0 = r9;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_001deef0:;
    r0 = (r4) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_001df538; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df538; }
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001df030; }
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001df1cc; }
    r1 = 0x8dbu;
    r6 = 0x0u;
    r0 = (0x1def34u) - (0x1a4u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0x100u;
    r2 = 0x0u;
    r3 = (r0 << 3u);
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((sp + 0x70u));
    r5 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001defd4; }
L_001def6c:;
    r7 = (r4) + ((r5 << 3u));
    r1 = (r7) + (0x1000u);
    r1 = (r1) + (0x390u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x76u));
    r0 = _cfg_rd8((r8 + 0x3u));
    r1 = (r1) - (0xau);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001defc4; }
    r0 = (r7) + (0x1000u);
    r0 = (r0) + (0x390u);
    r1 = (r9) + ((r6 << 3u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r6 = (r6) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_001defc4:;
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001def6c; }
L_001defd4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r9; }
    if (!Z) { r1 = 0x0u; }
    _cfg_wr32((r4 + 0x5b4u), r6);
    if (Z) { goto L_001df008; }
L_001defe8:;
    r2 = (r4) + ((r1 << 3u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r0 = _b + 8u;
    }
    r2 = (r2) + (0x1000u);
    r2 = (r2) + (0x390u);
    r6 = _cfg_sub_f(r6, 0x1u, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_001defe8; }
L_001df008:;
    r0 = r9;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r3 = 0x2dcf34u;
    r1 = _cfg_rd32((r4 + 0x5b4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001df1dc;
L_001df030:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = (r2) + (0x460u);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r3 = 0x2dcf34u;
    r1 = _cfg_rd32((r4 + 0x5b4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    r5 = 0x0u;
    r9 = r5;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = 0x0u; }
    if (!C || Z) { goto L_001df1dc; }
L_001df070:;
    r10 = (r4) + ((r9 << 3u));
    r2 = (r10) + (0x1000u);
    r0 = 0x1fffcu;
    r1 = _cfg_rd32((r2 + 0x394u));
    r0 = (r0) & (r1);
    r0 = (r0) | (r11); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001df1b8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r5) & (0x1u); }
    if (Z || (N != V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_001df0f4; }
    r3 = _cfg_rd32((r2 + 0x394u));
    r12 = _cfg_rd32((r2 + 0x390u));
    r3 = (r3 << 15u);
    r3 = (r3) | ((r12 >> 17u));
    r3 = (r3 >> 17u);
L_001df0b8:;
    r12 = (r4) + ((r1 << 3u));
    r6 = (r12) + (0x9400u);
    r6 = (r6) + (0x38u);
    r7 = 0x0u;
    r12 = _cfg_rd32(r6);
    r6 = _cfg_rd32((r6 + 0x4u));
    r6 = (r6 << 15u);
    r12 = (r6) | ((r12 >> 17u));
    r6 = (r7) ^ (r7);
    r12 = (r3) ^ ((r12 >> 17u));
    r12 = (r12) | (r6); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_001df180; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df0b8; }
L_001df0f4:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_001df17c; }
    r2 = (r2) + (0x390u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2 << 15u);
    r1 = (r2) | ((r1 >> 17u));
    r2 = (r1 >> 17u);
L_001df110:;
    r3 = (r4) + ((r0 << 3u));
    r1 = (r3) + (0x9400u);
    r1 = (r1) + (0x38u);
    r7 = 0x0u;
    r6 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32(r1);
    r1 = r0;
    r6 = (r6 << 15u);
    r12 = (r6) | ((r12 >> 17u));
    r6 = (r7) ^ (r7);
    r12 = (r2) ^ ((r12 >> 17u));
    r12 = (r12) | (r6); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_001df180; }
    r1 = (r3) + (0x8000u);
    r1 = (r1) + (0x1440u);
    r6 = 0x0u;
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x1u);
    r12 = (r12 << 15u);
    r3 = (r12) | ((r3 >> 17u));
    r12 = (r6) ^ (r6);
    r3 = (r2) ^ ((r3 >> 17u));
    r3 = (r3) | (r12); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_001df180; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df110; }
L_001df17c:;
    r1 = r0;
L_001df180:;
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df1b8; }
    r2 = 0x1u;
    r1 = r2;
    r0 = (r2) + (0x460u);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = (r10) + (0x1300u);
    r1 = (r4) + ((r5 << 3u));
    { u32 _a = (r0 + 0x90u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r1) + (0x9400u);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    { u32 _a = (r0 + 0x38u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    if (N == V) { goto L_001df1dc; }
L_001df1b8:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (C && !Z) { goto L_001df070; }
    goto L_001df1dc;
L_001df1cc:;
    r3 = 0x2d0498u;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001df1dc:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001df31c; }
L_001df1ec:;
    r0 = _cfg_rd32((sp + 0x68u));
    r3 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0) & (0x1u); }
    if (Z) { r1 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001df254; }
    r12 = (r4) + ((r2 << 3u));
    r5 = (r12) + (0x1000u);
    r12 = _cfg_rd32((r5 + 0x390u));
    r5 = _cfg_rd32((r5 + 0x394u));
    r5 = (r5 << 15u);
    r12 = (r5) | ((r12 >> 17u));
    r12 = (r12 >> 17u);
L_001df228:;
    r5 = (r4) + ((r3 << 1u));
    r5 = (r5) + (0x6200u);
    r6 = 0x0u;
    r5 = _cfg_rd16((r5 + 0x78u));
    r6 = (r6) ^ (r6);
    r5 = (r5) ^ (r12);
    r5 = (r5) | (r6); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_001df2c8; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df228; }
L_001df254:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_001df2c4; }
    r3 = (r4) + ((r2 << 3u));
    r12 = (r3) + (0x1000u);
    r12 = (r12) + (0x390u);
    { u32 _b = r12;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r12 = (r12 << 15u);
    r3 = (r12) | ((r3 >> 17u));
    r12 = (r3 >> 17u);
L_001df278:;
    r3 = (r4) + ((r1 << 1u));
    r6 = (r3) + (0x6200u);
    r7 = 0x0u;
    r5 = _cfg_rd16((r6 + 0x78u));
    r7 = (r7) ^ (r7);
    r3 = r1;
    r5 = (r5) ^ (r12);
    r5 = (r5) | (r7); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_001df2c8; }
    r5 = _cfg_rd16((r6 + 0x7au));
    r6 = 0x0u;
    r6 = (r6) ^ (r6);
    r5 = (r5) ^ (r12);
    r5 = (r5) | (r6); _cfg_logic_f(r5, N, Z);
    r3 = (r1) + (0x1u);
    if (Z) { goto L_001df2c8; }
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { goto L_001df278; }
L_001df2c4:;
    r3 = r1;
L_001df2c8:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (C && !Z) { goto L_001df30c; }
    r0 = (r4) + ((r2 << 3u));
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x390u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r1 = (r4) + ((r3 << 1u));
    r1 = (r1) + (0x6200u);
    r0 = (r0 >> 17u);
    _cfg_wr16((r1 + 0x78u), r0);
    r0 = _cfg_rd32((sp + 0x68u));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x68u));
    _cfg_wr32(r0, r1);
L_001df30c:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C && !Z) { goto L_001df1ec; }
L_001df31c:;
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001df344; }
    r0 = _cfg_rd32((sp + 0x68u));
    r1 = _cfg_rd32((sp + 0x68u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (C && !Z) { r0 = 0xau; }
    _cfg_wr32(r1, r0);
L_001df344:;
    r7 = 0x1u;
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd32((sp + 0x68u));
    _cfg_wr32(sp, r7);
    r3 = r7;
    r2 = 0xau;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd32((sp + 0x68u));
    _cfg_wr32(sp, r7);
    r3 = 0x4u;
    r2 = 0x1u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x60u));
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001df3b0; }
    r0 = _cfg_rd32((sp + 0x84u));
    r1 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x78u));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
L_001df3b0:;
    r0 = 0x43dd68u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r5 + 0x420u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001df3e4; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r6 = (r0) + (0x11u);
L_001df3cc:;
    r0 = _cfg_rd8(r6);
    r1 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r7 = (r7) & ~((r0 >> 7u));
    if (Z) { goto L_001df3f8; }
    goto L_001df43c;
L_001df3e4:;
    /* nop/hint */
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r6 = (r0) + (0x12u);
    /* nop/hint */
    goto L_001df3cc;
L_001df3f8:;
    r0 = 0x6670u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + r5));
    if (Z) { goto L_001df428; }
    r0 = (r5) + (0x6000u);
    r3 = 0x207280u;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001df43c;
L_001df428:;
    r0 = (r5) + (0x6000u);
    r3 = 0x2e4abcu;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001df43c:;
    r0 = _cfg_rd8(r6);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001df490; }
    r0 = 0x6670u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + r5));
    if (Z) { goto L_001df47c; }
    r0 = (r5) + (0x6000u);
    r3 = 0x1d1c78u;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001df490;
L_001df47c:;
    r0 = (r5) + (0x6000u);
    r3 = 0x2c6e04u;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001df490:;
    r0 = _cfg_rd8(r6);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x31u, N, Z, C, V);
    if (!Z) { goto L_001df4e4; }
    r0 = 0x6670u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + r5));
    if (Z) { goto L_001df4d0; }
    r0 = (r5) + (0x6000u);
    r3 = 0x219624u;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001df4e4;
L_001df4d0:;
    r0 = (r5) + (0x6000u);
    r3 = 0x2f2878u;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001df4e4:;
    r0 = _cfg_rd8(r6);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001df538; }
    r0 = 0x6670u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + r5));
    if (Z) { goto L_001df524; }
    r0 = (r5) + (0x6000u);
    r3 = 0x1f643cu;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001df538;
L_001df524:;
    r0 = (r5) + (0x6000u);
    r3 = 0x2dceacu;
    r2 = 0x2u;
    r0 = (r0) + (0x278u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001df538:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001df570; }
    r0 = _cfg_rd32((sp + 0x74u));
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df570; }
    r0 = (r4) + (0x5b0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r1 = _cfg_rd32((sp + 0x78u));
    if (!C || Z) { r0 = 0xcu; }
    if (C && !Z) { r0 = 0x2u; }
    _cfg_wr32(r1, r0);
L_001df570:;
    r1 = _cfg_rd32((sp + 0x88u));
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
L_001df57c:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001de2bc;
L_001df594:;
    sp = (sp) + (0xacu);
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

} // namespace smt4::camp
