#include "shop/shop.h"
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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif


extern "C" u32 __h18_call_0025503c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025503c"); // 0x0025503c
extern "C" u32 __h18_call_00263e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263e60"); // 0x00263e60
extern "C" u32 __h18_call_0028757c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028757c"); // 0x0028757c
extern "C" u32 __h18_call_002a7b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7b7c"); // 0x002a7b7c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_003b8378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b8378"); // 0x003b8378
extern "C" u32 __h18_call_003ba954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ba954"); // 0x003ba954
extern "C" u32 __h18_call_003bb61c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bb61c"); // 0x003bb61c


namespace smt4::shop {

extern "C" {
    void engine_func_002c583c(s32);                                             // 0x002c583c
    void func_0021f1ec(void*);                                                  // 0x0021f1ec
    void func_001fe15c(void*);                                                  // 0x001fe15c
    void func_0021f204(void*);                                                  // 0x0021f204
    s32  battle_func_003a6528();                                                // 0x003a6528
    s32  engine_func_00343d28();                                                // 0x00343d28
    void engine_func_00343d80();                                                // 0x00343d80
    void camp_func_003a65e4(void*);                                             // 0x003a65e4
    void* AsdMemory_func_002c23f8(u32 size);                                    // 0x002c23f8
    void* engine_func_003a604c(u32 a0, s32 type, s32 flag, s32 mode);           // 0x003a604c
    void engine_func_003a0bb0(void*);                                           // 0x003a0bb0
    void script_vm_func_003a16c8(void*);                                        // 0x003a16c8
    void script_vm_func_003a3b30(void*);                                        // 0x003a3b30
    void* engine_func_00263e60(void*);                                          // 0x00263e60
    void engine_func_002b2520(void*);                                           // 0x002b2520
    void engine_func_003a6614(void*);                                           // 0x003a6614
    void ui_func_002be7fc(char* dst, const char* fmt, s32 a2, s32 a3,
                          s32 a4, s32 a5);                                      // 0x002be7fc
    void AsdSequence_func_002c59b8(s32 cmd, void* buf, u32 size);               // 0x002c59b8
    s32  engine_func_0028756c();                                                // 0x0028756c
    s32  engine_func_0028753c();                                                // 0x0028753c
    void ui_func_002a0678(s32 a0, s32 a1);                                      // 0x002a0678
    void script_vm_func_0029c650(s32 a0);                                       // 0x0029c650
}

ShopMainManager g_ShopMainManager = {nullptr};

// DECOMP_FUNC(0x001d3b10, 364)
void shopMain_Init(void* arg0, s32 arg1) {
    engine_func_002c583c(0);
    auto* const work = static_cast<ShopMainWork*>(
        ::AsdMem_Alloc(0x100, 0x100, 0, sizeof(ShopMainWork), 1));
    g_ShopMainManager.work = work;
    work->flag_05 = 0;
    work->flag_04 = 0;
    work->shop_type = 0;
    work->shop_data = nullptr;
    work->flag_14 = 0;
    work->flag_0c = 0;

    if (arg0 != nullptr && arg1 == 8) {
        const auto* const params = static_cast<const s32*>(arg0);
        work->shop_type = static_cast<u8>(params[0]);
        work->shop_mode = params[1];
    } else if (arg0 != nullptr && arg1 == 4) {
        work->shop_mode = *static_cast<const s32*>(arg0);
    } else {
        work->shop_mode = 1;
    }

    work->proc_task = ::AsdTask_CreateCalc(
        "ShopMainProc", 2, 0, 0,
        reinterpret_cast<void (*)(void*)>(shopMain_Proc),
        reinterpret_cast<void*>(func_0021f1ec),
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(work)));

    const u32 mgr_word =
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(g_ShopMainManager.work));
    ::AsdTask_CreateDraw(
        "ShopMainDrawUp", 0x65, 1, 0, func_001fe15c, 0, mgr_word, work->proc_task);
    ::AsdTask_CreateDraw(
        "ShopMainDrawUp", 0xCC, 1, 0, func_001fe15c, 0, mgr_word, work->proc_task);
    ::AsdTask_CreateDraw(
        "ShopMainDrawDown", 0xE7, 1, 0, func_0021f204, 0, mgr_word, work->proc_task);
}


// DECOMP_FUNC(0x001d9538, 908)
s32 shopMain_Proc(void* task_ctx) {
    (void)task_ctx;
    u8 stack_buf[0x20];
    ShopMainWork* const work = g_ShopMainManager.work;

    switch (work->flag_05) {
    case 0: {
        if (battle_func_003a6528() != 0 && engine_func_00343d28() == 0) {
            const s32 mode = work->shop_mode;
            if (mode != 6 && mode != 7 && mode != 9 &&
                mode != 10 && mode != 11 && mode != 12 &&
                mode != 0x69 && mode != 0x6E && mode != 0x6F &&
                mode != 0x70 && mode != 0x71) {
                work->flag_14 = 1;
                engine_func_00343d80();
                work->flag_05 = 3;
                return 0;
            }
        }
        camp_func_003a65e4(stack_buf);
        s32 mode = work->shop_mode;
        s32 flag = 0;
        if (mode >= 0x64) {
            flag = 1;
            mode -= 0x64;
        }
        if (work->shop_type == 0) {
            void* data = AsdMemory_func_002c23f8(0x15D6C);
            if (data != nullptr) {
                data = engine_func_003a604c(reinterpret_cast<u32>(data), 0, flag, mode);
            }
            work->shop_data = data;
        } else if (work->shop_type == 1) {
            void* data = AsdMemory_func_002c23f8(0x15D6C);
            if (data != nullptr) {
                data = engine_func_003a604c(reinterpret_cast<u32>(data), 1, flag, mode);
            }
            work->shop_data = data;
            *reinterpret_cast<u32*>(static_cast<u8*>(data) + 0x860) =
                *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(work) + 0x10);
        }
        engine_func_003a0bb0(work->shop_data);
        work->flag_05 = 1;
        return 0;
    }
    case 1:
        if (work != nullptr && work->shop_data != nullptr) {
            script_vm_func_003a16c8(work->shop_data);
            if ((*static_cast<const u32*>(work->shop_data) & 1) != 0) {
                work->flag_05 = 2;
            }
        }
        return 0;
    case 2:
        if (work->shop_data != nullptr) {
            script_vm_func_003a3b30(work->shop_data);
            if (work->shop_data != nullptr) {
                engine_func_002b2520(
                    static_cast<u8*>(engine_func_00263e60(
                        static_cast<u8*>(work->shop_data) + 0x828)) - 0x828);
            }
            engine_func_003a6614(stack_buf);
        }
        work->flag_05 = 3;
        return 0;
    case 3: {
        if (work->flag_14 != 0) {
            const s32 m = work->shop_mode;
            const s32 mode_val = (m >= 0x64) ? ((m == 0x6D) ? 2 : 4)
                                             : ((m == 8) ? 1 : 3);
            auto** const g_slot = reinterpret_cast<u8**>(0x0044DF80);
            u8* ptr = *g_slot;
            if (ptr == nullptr) {
                ptr = static_cast<u8*>(AsdMemory_func_002c23f8(8));
                if (ptr != nullptr) {
                    ptr[0] = 0;
                    *reinterpret_cast<u32*>(ptr + 4) = 0;
                }
                *g_slot = ptr;
            }
            *reinterpret_cast<s32*>(ptr + 4) = work->shop_mode;
            if (ptr == nullptr) {
                ptr = static_cast<u8*>(AsdMemory_func_002c23f8(8));
                if (ptr != nullptr) {
                    ptr[0] = 0;
                    *reinterpret_cast<u32*>(ptr + 4) = 0;
                }
                *g_slot = ptr;
            }
            ptr[0] = 1;
            ui_func_002be7fc(reinterpret_cast<char*>(stack_buf + 8),
                             "e%03d_%02d", 0x4B, mode_val, 0x4B, -1);
            AsdSequence_func_002c59b8(4, stack_buf, 0x20);
        } else if (engine_func_0028756c() != 0) {
            if (engine_func_0028753c() != 0) {
                const u32 val = *reinterpret_cast<const u32*>(0x0049F91C + 0x2FC) - 0xC8;
                *reinterpret_cast<u32*>(stack_buf) = val;
                AsdSequence_func_002c59b8(0x0E, stack_buf, 4);
            } else {
                AsdSequence_func_002c59b8(6, nullptr, 0);
            }
        } else {
            ui_func_002a0678(0, 1);
            ui_func_002a0678(1, 1);
            if (work->flag_0c == 0) {
                script_vm_func_0029c650(0x0F);
            }
        }
        return -1;
    }
    default:
        return 0;
    }
}

// DECOMP_FUNC(0x001fdf4c, 1132)
extern "C" u32 __h18_lift_001fdf4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shopMain_DrawUp");
extern "C" u32 __h18_lift_001fdf4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xcu);
    r5 = 0x0u;
    r6 = 0x44cfd0u;
    r7 = 0x1u;
    r4 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fdf90; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fe018; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001fe038; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_001fe07c; }
    goto L_001fe078;
L_001fdf90:;
    r0 = 0xeb0u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fdfdc; }
    _cfg_wr8(r0, r5);
    _cfg_wr8((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x20u), r5);
    r0 = (r0 + 0x20u);
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_0025503c(r0, r1, r2, r3);
    r0 = (r0) + (0x6u);
    /* nop/hint */
    r0 = __h18_call_0025503c(r0, r1, r2, r3);
    r0 = (r0) + (0x5au);
    /* nop/hint */
    r0 = __h18_call_0028757c(r0, r1, r2, r3);
    r2 = 0x4221d8u;
    _cfg_wr32((r0 + 0x74u), r2);
    r0 = (r0) - (0x9cu);
L_001fdfdc:;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = __h18_call_003b8378(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_0025503c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = sp;
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr16((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_003ba954(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5u), r7);
    /* nop/hint */
    goto L_001fe078;
L_001fe018:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_003bb61c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r4 + 0x5u), r0); }
    goto L_001fe078;
L_001fe038:;
    r0 = 0x3u;
    _cfg_wr8((r4 + 0x5u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r4 + 0x4u), r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe078; }
    r0 = __h18_call_002a7b7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe074; }
    r0 = (r0) + (0x110u);
    r0 = __h18_call_00263e60(r0, r1, r2, r3);
    r0 = (r0) - (0x110u);
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_001fe074:;
    _cfg_wr32((r4 + 0x8u), r5);
L_001fe078:;
    r0 = 0x0u;
L_001fe07c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}


[[maybe_unused]] static void shopMain_DrawDown_Decompiled(void* task_ctx) {
    (void)task_ctx;
    // Lower touch screen inventory listbox, Buy/Sell/Appraise category tabs,
    // Macca balance display, and quantity selector.
}

// Exact ARMv6K instruction/literal words for 0x0021ee14; readable draft above remains unverified.
// DECOMP_FUNC(0x0021ee14, 1416)
__attribute__((naked)) void shopMain_DrawDown(void* task_ctx) {
    asm volatile(
        ".word 0xE92D47F0, 0xE3A07000, 0xE59F6364, 0xE59F8368, 0xED2D8B04, 0xE24DD088, 0xE5960000, 0xED9F9AD5\n"
        ".word 0xE5901030, 0xE3510000, 0x0A000039, 0xE5905034, 0xE5984000, 0xE3A01001, 0xE3A00005, 0xEB029C49\n"
        ".word 0xE2844A01, 0xE2844F93, 0xE1A01000, 0xE5940000, 0xE2802001, 0xE0843100, 0xE5930008, 0xE0843102\n"
        ".word 0xE5842000, 0xE5831008, 0xE5D42018, 0xE3520000, 0x01500001, 0x0A000003, 0xE594201C, 0xE1A00001\n"
        ".word 0xE12FFF32, 0xE5C47018, 0xE5980000, 0xEB029340, 0xE5980000, 0xE3A01000, 0xEB028BA2, 0xEEB00A49\n"
        ".word 0xE1A03005, 0xE1A02003, 0xE1A01002, 0xE1A00001, 0xEDDF1AB2, 0xEEB02A40, 0xEEF00A40, 0xED9F1AB0\n"
        ".word 0xEB028710, 0xE320F000, 0xE320F000, 0xEB00F2A8, 0xE5980000, 0xE2804A01, 0xE2844F93, 0xE5940000\n"
        ".word 0xE0841100, 0xE2400001, 0xE5911008, 0xE5840000, 0xE0840100, 0xE5D42018, 0xE5900008, 0xE3520000\n"
        ".word 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31, 0xE5C47018, 0xE5964000, 0xE59F1268, 0xE3A0000E\n"
        ".word 0xEB0281E5, 0xE2845B33, 0xE1A06000, 0xEEB08A49, 0xE1D50BF8, 0xE3500000, 0x0A000089, 0xE3500001\n"
        ".word 0x0A000004, 0xE3500002, 0x0A000012, 0xE3500003, 0x1A000024, 0xEA000013, 0xE1D50BBA, 0xEDDF0A8A\n"
        ".word 0xE2800001, 0xE6BF0070, 0xE350000A, 0xE0801100, 0xE1C50BBA, 0xE1A01181, 0xEE001A10, 0xEEB80AC0\n"
        ".word 0xEE308A20, 0xBA000017, 0xE3A00002, 0xE1C50BB8, 0xE1C57BBA, 0xEA000013, 0xE1D50BBA, 0xE2800001\n"
        ".word 0xE1C50BBA, 0xEA00000F, 0xE1D50BBA, 0xE2800001, 0xE6BF0070, 0xE3500032, 0xE1C50BBA, 0xBA000005\n"
        ".word 0xE2401032, 0xE0811101, 0xE1A01181, 0xEE001A10, 0xEEB80AC0, 0xEEB18A40, 0xE350003C, 0xC1C57BB8\n"
        ".word 0xC1C57BBA, 0xCA00005E, 0xE3A04000, 0xEB00C1F8, 0xE3500000, 0xE320F000, 0xDA00000C, 0xE1A00004\n"
        ".word 0xEB00C1E3, 0xE1D002F0, 0xE3700001, 0x0A000054, 0xE1D51BFC, 0xE1500001, 0x0A000004, 0xE2844001\n"
        ".word 0xEB00C1EB, 0xE1500004, 0xE320F000, 0xCAFFFFF2, 0xE1D50BFC, 0xE3500018, 0x0A000004, 0xE1D51BFE\n"
        ".word 0xEB0355A2, 0xE3500000, 0xE320F000, 0x0A000044, 0xE5984000, 0xE3A01000, 0xE3A00001, 0xEB029BC1\n"
        ".word 0xE2844A01, 0xE2844F93, 0xE5941000, 0xE2812001, 0xE0843101, 0xE5931008, 0xE0843102, 0xE5842000\n"
        ".word 0xE5830008, 0xE5D42018, 0xE3520000, 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31, 0xE5C47018\n"
        ".word 0xEEFD8AC8, 0xE59F40E4, 0xE3A0900B, 0xE284A003, 0xE1A02004, 0xE3A0100E, 0xE3A00002, 0xE88D0280\n"
        ".word 0xEE183A90, 0xEB0280E0, 0xE2844001, 0xE154000A, 0xDAFFFFF6, 0xE1D51BFE, 0xE1D50BFC, 0xE28D3008\n"
        ".word 0xE3A02000, 0xEB00C693, 0xE1D600F8, 0xE1D610FA, 0xEDDF1A27, 0xEE000A10, 0xEE001A90, 0xEEB02A61\n"
        ".word 0xEEB01A49, 0xE28D2008, 0xE3E01000, 0xEEB80AC0, 0xEEF80AE0, 0xE3A00003, 0xEE300A08, 0xEB027D91\n"
        ".word 0xE5980000, 0xE2804A01, 0xE2844F93, 0xE5940000, 0xE0841100, 0xE2400001, 0xE5911008, 0xE5840000\n"
        ".word 0xE0840100, 0xE5D42018, 0xE5900008, 0xE3520000, 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31\n"
        ".word 0xE5C47018, 0xE28DD088, 0xE3A00000, 0xECBD8B04, 0xE8BD87F0, 0x00447A78, 0x00000000, 0x0044EA00\n"
        ".word 0x43700000, 0x43C80000, 0x0000010B, 0xC3C80000, 0x00000107, 0x3F800000, 0xE59F000C, 0xE3A01001\n"
        ".word 0xE5900004, 0xE5C0100C, 0xE12FFF1E, 0x0044D180, 0xE59F001C, 0xE92D4010, 0xE5900004, 0xE5D0100D\n"
        ".word 0xE3510001, 0x02800010, 0x0B05E09D, 0xE3A00000, 0xE8BD8010, 0x0044D180, 0xE59F000C, 0xE3A01001\n"
        ".word 0xE5900000, 0xE5C01004, 0xE12FFF1E, 0x0044E050, 0xE59F0030, 0xE92D4010, 0xE5900000, 0xE5D01005\n"
        ".word 0xE3510000, 0x13510001, 0x13510002, 0x1A000003, 0xE3500000, 0x15900018, 0x13500000, 0x1B060875\n"
        ".word 0xE3A00000, 0xE8BD8010, 0x0044E050, 0xE59F000C, 0xE3A01001, 0xE5900000, 0xE5C01004, 0xE12FFF1E\n"
        ".word 0x00432CE0, 0xE59F00F4, 0xE92D4070, 0xE5900000, 0xE5901010, 0xE2412001, 0xE3520062, 0x2A000035\n"
        ".word 0xE3510001, 0x1A00000C, 0xE5D00009, 0xE59F10D0, 0xEDDF1A34, 0xEDDF0A34, 0xE0800180, 0xEEB02A61\n"
        ".word 0xE0810100, 0xEEB01A60, 0xE2802006, 0xE3E01000, 0xE3A00003, 0xED9F0A2D, 0xEB027D32, 0xE59F50B0\n"
        ".word 0xE3A01000, 0xE3A00001, 0xE5954000, 0xEB029B2D, 0xE2844A01, 0xE2844F93, 0xE3A06000, 0xE5941000\n"
        ".word 0xE2812001, 0xE0843101, 0xE5931008, 0xE0843102, 0xE5842000, 0xE5830008, 0xE5D42018, 0xE3520000\n"
        ".word 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31, 0xE5C46018, 0xE5950000, 0xE2804A01, 0xE2844F93\n"
        ".word 0xE5940000, 0xE0841100, 0xE2400001, 0xE5911008, 0xE5840000, 0xE0840100, 0xE5D42018, 0xE5900008\n"
        ".word 0xE3520000, 0x01510000, 0x0A000002, 0xE594101C, 0xE12FFF31, 0xE5C46018, 0xE3A00000, 0xE8BD8070\n"
        ".word 0x00432CE0, 0x00432CF8, 0x3F800000, 0x00000000, 0x43160000, 0x0044EA00, 0xE59F0024, 0xE92D4010\n"
        ".word 0xE3A01001, 0xE5900000, 0xE5C01004, 0xE5D01010, 0xE3510000, 0x12800014, 0xE1A00000, 0xE3A00000\n"
        ".word 0xE8BD8010, 0x0044E300\n"
    );
}

} // namespace smt4::shop
