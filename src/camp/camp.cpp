#include "camp/camp.h"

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

extern "C" u32 __h18_call_001a7c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a7c38"); // 0x001a7c38
extern "C" u32 __h18_call_001d12b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001d12b0"); // 0x001d12b0
extern "C" u32 __h18_call_0020592c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020592c"); // 0x0020592c
extern "C" u32 __h18_call_0025452c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025452c"); // 0x0025452c
extern "C" u32 __h18_call_0026ba2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ba2c"); // 0x0026ba2c
extern "C" u32 __h18_call_0026c8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c8c0"); // 0x0026c8c0
extern "C" u32 __h18_call_0026c97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c97c"); // 0x0026c97c
extern "C" u32 __h18_call_0026cad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cad4"); // 0x0026cad4
extern "C" u32 __h18_call_0026cc2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cc2c"); // 0x0026cc2c
extern "C" u32 __h18_call_0026d3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d3b0"); // 0x0026d3b0
extern "C" u32 __h18_call_0026d64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d64c"); // 0x0026d64c
extern "C" u32 __h18_call_00292e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e88"); // 0x00292e88
extern "C" u32 __h18_call_002935ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002935ec"); // 0x002935ec
extern "C" u32 __h18_call_00293a30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00293a30"); // 0x00293a30
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002e3684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e3684"); // 0x002e3684
extern "C" u32 __h18_call_002eff60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002eff60"); // 0x002eff60



extern "C" u32 __h18_call_00262edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262edc"); // 0x00262edc
extern "C" u32 __h18_call_00262f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262f6c"); // 0x00262f6c
extern "C" u32 __h18_call_00269ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00269ee0"); // 0x00269ee0
extern "C" u32 __h18_call_0026a62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a62c"); // 0x0026a62c
extern "C" u32 __h18_call_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ace0"); // 0x0026ace0
extern "C" u32 __h18_call_0026bc28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026bc28"); // 0x0026bc28
extern "C" u32 __h18_call_0026bed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026bed8"); // 0x0026bed8
extern "C" u32 __h18_call_002831f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002831f0"); // 0x002831f0
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc"); // 0x0028ab8c
extern "C" u32 __h18_call_0028ba60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PartyPanel_DrawAndCalc"); // 0x0028ba60
extern "C" u32 __h18_call_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init"); // 0x0028c2a8
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_002976a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976a4"); // 0x002976a4
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_00298d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298d74"); // 0x00298d74
extern "C" u32 __h18_call_0029a03c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a03c"); // 0x0029a03c
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002d65fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d65fc"); // 0x002d65fc
extern "C" u32 __h18_call_003c9ebc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("UniteCtrl_func_003c9ebc"); // 0x003c9ebc
extern "C" u32 __h18_call_003eb280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003eb280"); // 0x003eb280


namespace smt4::camp {

extern "C" {
    void  engine_func_00330024(void*);                                          // 0x00330024
    void  func_00329410(void*);                                                 // 0x00329410
    void  ui_func_0032b070(void*);                                              // 0x0032b070
    s32   script_vm_func_002c0ba8(u32 id);                                      // 0x002c0ba8
    void  camp_func_002488a8(void* work, s32 a1);                               // 0x002488a8
    void  camp_func_002976ac(s32 a0);                                           // 0x002976ac
    void* Tbb_GetGlobalSubTable(s32 a0, s32 a1);                                // 0x002c0ec4
    void* Tbb_GetPayloadData(void* tbl);                                        // 0x002c0e9c
    u32   Tbb_GetRowCount(void* tbl);                                           // 0x002c0e4c
    void  camp_func_002c3344(void* group);                                      // 0x002c3344
    void  camp_func_002c32f8(void* group, u32 a1, u32 a2, u32 a3,
                             u32 a4, u32 a5, u32 a6, u32 a7,
                             u32 a8, u32 a9, u32 a10);                          // 0x002c32f8
    void  camp_func_002bdb2c(void* sprite, s32 type, s32 id,
                             void* group, u32 a4, f32 scale);                   // 0x002bdb2c
    void  camp_func_002bdac0(void* sprite, s32 anim, s32 a2);                   // 0x002bdac0
    void  camp_func_002bf030(void* sprite, s32 anim);                           // 0x002bf030
    void* script_vm_func_002c5e2c(const char* path);                            // 0x002c5e2c
    void* scrScriptProcess_func_002972f8(void* bf, void* mbm);                  // 0x002972f8
    extern const u8 g_GauntletAppMenuTable_00402994;                            // 0x00402994
}

CampWork* g_CampWork = nullptr;                         // 0x0043DA90
GauntletAppMenuWork* g_GauntletAppMenuWork = nullptr;   // 0x0043DC88

//
void Camp_Init_Decompiled() {
    CampWork* work = g_CampWork;
    if (work == nullptr) {
        work = reinterpret_cast<CampWork*>(ui::AsdMem_Alloc(sizeof(CampWork), 0x100));
        g_CampWork = work;
    }

    ui::AsdMem_Zero(work, sizeof(CampWork));
    work->calc_task = ui::AsdTask_CreateCalc("Camp Calc", 1, 0, 0, Camp_Calc, 0, 0);
    work->state = 1;
}

//
void Camp_Calc_Decompiled(void* arg) {
    (void)arg;
    CampWork* work = g_CampWork;
    if (work == nullptr || work->state == 0) {
        return;
    }

    // Top-level Camp state machine
    switch (work->state) {
        case 1: // Opening Camp menu (fade in Demonica top and bottom screens)
            work->state = 2;
            break;
        case 2: // Main menu navigation: Items, Skills, Demonica Apps, Party, Quest, System
            break;
        case 3: // Sub-menu active (Gauntlet Apps, Status, Config)
            break;
        case 4: // Closing / Exit Camp
            work->state = 0;
            break;
        default:
            break;
    }
}

//
void PartyPanel_DrawAndCalc_Decompiled(void* arg) {
    (void)arg;
    CampWork* work = g_CampWork;
    if (work == nullptr || work->state == 0) {
        return;
    }

    // Bottom screen party panel slots & HP/MP gauge rendering pass
    ui::UiGpu_BeginPass(ui::g_AsdGpuState);
    ui::UiGpu_SetViewportParams(0, 0);

    auto* layer = reinterpret_cast<u32*>(ui::g_AsdGpuState + 0x124C);
    const u32 old_depth = *layer;
    *layer = old_depth + 1;
    auto* layer_entry = reinterpret_cast<u32*>(ui::g_AsdGpuState + 0x124C + 8);
    layer_entry[*layer] = 1;

    // Draw active party member slots (Flynn + 3 demons)
    for (s32 i = 0; i < 4; ++i) {
        ui::UiSprite_DrawPanelDirect(2, 0x0E, 0x20 + i, 80 * i, 160, 1);
    }

    if (*layer > 0) {
        *layer = *layer - 1;
    }
}

// DECOMP_FUNC(0x0028a688, 1284)


//
extern "C" u32 __h18_lift_0028a688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Init");
extern "C" u32 __h18_lift_0028a688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r9 = 0x1u;
    r8 = 0x43da90u;
    r5 = 0x25c4u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028a6d4; }
    r1 = 0x1f33u;
    r0 = (0x28a6b8u) + (0x354u);
    r0 = r0;
    r1 = 0x100u;
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r8, r0);
L_0028a6d4:;
    r4 = r0;
    r1 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r7 = 0x493784u;
    r0 = r7;
    r0 = __h18_call_003eb280(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    r0 = 0x32cb08u;
    r6 = 0x0u;
    r3 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = r6;
    r1 = 0x2u;
    r0 = (0x28a718u) + (0x328u);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r5 = 0x18b1a4u;
    _cfg_wr32(r4, r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x7au;
    r0 = (0x28a740u) + (0x310u);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xd8u;
    r0 = (0x28a764u) + (0x2fcu);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = 0x1a001cu;
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xe7u;
    r0 = (0x28a78cu) + (0x2ecu);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r5 = _cfg_rd32(r8);
    r0 = 0x3u;
    _cfg_wr8((r5 + 0xacu), r6);
    _cfg_wr8((r5 + 0xadu), r0);
    r0 = 0x49f91cu;
    _cfg_wr8((r7 + 0xau), r6);
    _cfg_wr8((r0 + 0x34u), r6);
    r0 = __h18_call_002976a4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002d65fc(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x228u);
    r7 = r0;
    r4 = r0;
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x402734u;
    r0 = 0x150u;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r2 = 0x30u;
    _cfg_wr32((sp + 0xcu), r6);
    _cfg_wr32((sp + 0x10u), r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = (r1) - (0x30u);
    r2 = 0x6cu;
    r1 = (r3) - (0x6cu);
    r0 = r4;
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r10 = 0xc9u;
    r3 = r4;
    s[0] = s[16];
    r0 = (r5) + ((r10 << 3u));
    r2 = 0x0u;
    r1 = 0x1du;
    r6 = r0;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x1du;
    r6 = r0;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x1du;
    r0 = (r5) + (0x760u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x8u;
    r0 = (r5) + (0x760u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x3ecu);
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x1du;
    r6 = r0;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x800u);
    r3 = r4;
    r0 = (r0) + (0x78u);
    r2 = 0x0u;
    r1 = 0x1du;
    r4 = r0;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0028a918:;
    s[0] = s[16];
    r0 = ((r4 << 3u)) - (r4);
    r3 = r7;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x22u;
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x800u);
    r6 = (r6) + (0x104u);
    r1 = 0x1du;
    r0 = r6;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0028a918; }
    s[0] = s[16];
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x164u);
    r3 = r7;
    r2 = 0x0u;
    r1 = 0x1du;
    r4 = r0;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x98u), r9);
    /* nop/hint */
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x4au;
    r0 = (r5) + (0xdf0u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_0026a62c(r0, r1, r2, r3);
    r0 = 0xcu;
    /* nop/hint */
    r0 = __h18_call_0026a62c(r0, r1, r2, r3);
    r0 = 0xdu;
    /* nop/hint */
    r0 = __h18_call_0026a62c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00262f6c(r0, r1, r2, r3);
    r4 = 0x79fu;
    r6 = _cfg_rd32(r8);
    r5 = 0x0u;
    r7 = (r4) + (0x63u);
    goto L_0028aaa0;
L_0028aa94:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    if (Z) { goto L_0028aa94; }
L_0028aaa0:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_00262edc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028aad8; }
    r0 = r4;
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028aad8; }
    r0 = (r6) + ((r5 << 1u));
    r0 = (r0) + (0x1d00u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r0 + 0xb4u), r4);
L_0028aad8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C || Z) { goto L_0028aa94; }
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x1u;
    r2 = 0xbu;
    r0 = (r6) + (0x240u);
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_002831f0(r0, r1, r2, r3);
    r0 = 0x11u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x12u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x13u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x14u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x15u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x16u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x17u;
    /* nop/hint */
    r0 = __h18_call_0029a03c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028ba60(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r2 = (~(0x0u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = 0x1u;
    r0 = r0;
    return __h18_call_0028ab8c(r0, r1, r2, r3);
}
// DECOMP_FUNC(0x0028ab8c, 3796)


//
extern "C" u32 __h18_lift_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc");
extern "C" u32 __h18_lift_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r8 = r0;
    r10 = r2;
    r11 = r1;
    r0 = 0x43dcf0u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x400u);
    r2 = 0x1u;
    r1 = 0x4u;
    r0 = (r0) + (0x278u);
    _cfg_wr8((r4 + 0x66cu), r8);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = r0;
    r9 = 0x1u;
L_0028abd0:;
    r2 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0x1u);
    r2 = (r2) + (0x700u);
    r3 = (r4) + ((r0 << 3u));
    r3 = (r3) + (0x700u);
    r1 = (r1) + (0x2u);
    _cfg_wr16((r2 + 0x3cu), r9);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r3 + 0x3cu), r9);
    if (N != V) { goto L_0028abd0; }
    r5 = 0x0u;
L_0028ac00:;
    r1 = 0x0u;
    r7 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r7 + 0x6c8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r7 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r0 = _cfg_rd32((r7 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r2 = 0x0u;
    r0 = _cfg_rd32((r7 + 0x6c8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028ac00; }
    r5 = 0x0u;
L_0028ac48:;
    r1 = 0x0u;
    r7 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r7 + 0x6d8u));
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r2 = 0x0u;
    r0 = _cfg_rd32((r7 + 0x6d8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028ac48; }
    (void)_cfg_sub_f(r8, 0x11u, N, Z, C, V);
    if (!C) { switch (r8) { case 0u: goto L_0028acdc; case 1u: goto L_0028acf4; case 2u: goto L_0028ad34; case 3u: goto L_0028ade8; case 4u: goto L_0028ad34; case 5u: goto L_0028af38; case 6u: goto L_0028af38; case 7u: goto L_0028af38; case 8u: goto L_0028af38; case 9u: goto L_0028af38; case 10u: goto L_0028aed0; case 11u: goto L_0028af00; case 12u: goto L_0028addc; case 13u: goto L_0028addc; case 14u: goto L_0028addc; case 15u: goto L_0028ad34; case 16u: goto L_0028b424; default: break; } }
    goto L_0028b4c0;
L_0028acdc:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x20u), r9);
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028acf4:;
    r0 = 0x0u;
    r1 = r0;
    r2 = r0;
    _cfg_wr32((r4 + 0x678u), r0);
L_0028ad04:;
    r3 = (r4) + ((r1 << 3u));
    r1 = (r1) + (0x1u);
    r3 = (r3) + (0x700u);
    r12 = (r4) + ((r1 << 3u));
    r12 = (r12) + (0x700u);
    r2 = (r2) + (0x2u);
    _cfg_wr16((r3 + 0x3cu), r0);
    (void)_cfg_sub_f(r2, 0x18u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr16((r12 + 0x3cu), r0);
    if (N != V) { goto L_0028ad04; }
    goto L_0028acdc;
L_0028ad34:;
    r10 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr16((r4 + 0x38u), r0);
    r5 = r10;
    _cfg_wr8((r4 + 0x678u), r10);
L_0028ad48:;
    r7 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r7 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028ad84; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0xfu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028ad74; }
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_0028ad84; }
L_0028ad74:;
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x4u), N, Z); }
    if (Z) { goto L_0028ad8c; }
L_0028ad84:;
    r0 = 0x73cu;
    _cfg_wr16((r0 + r7), r10);
L_0028ad8c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028ad48; }
    r12 = 0x0u;
L_0028ad9c:;
    r2 = (r6) + (r12);
    r0 = 0x0u;
    r1 = 0x18u;
    r3 = (r2) + (0x9100u);
L_0028adac:;
    r2 = (r4) + ((r0 << 3u));
    r7 = _cfg_rd8s((r3 + 0x8u));
    r5 = _cfg_rd32((r2 + 0x738u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (Z) { r2 = (r2) + (0x700u); }
    if (Z) { _cfg_wr16((r2 + 0x3cu), r10); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028adac; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028ad9c; }
L_0028addc:;
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    goto L_0028b4cc;
L_0028ade8:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x670u), r11);
    r9 = r5;
    _cfg_wr16((r4 + 0x38u), r10);
L_0028adf8:;
    r7 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r7 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028ae1c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xf9u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0028ae24; }
L_0028ae1c:;
    r0 = 0x73cu;
    _cfg_wr16((r0 + r7), r9);
L_0028ae24:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028adf8; }
    r7 = 0x0u;
L_0028ae34:;
    r0 = _cfg_rd32((r4 + 0x670u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { goto L_0028aea4; }
    r0 = (r6) + (r7);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028aea4; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r8 = r0;
    r5 = 0x0u;
L_0028ae64:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028ae98; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    r0 = _cfg_rd16((r8 + 0x46u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0028ae98; }
    r0 = (r4) + ((r5 << 3u));
    r0 = (r0) + (0x700u);
    _cfg_wr16((r0 + 0x3cu), r9);
    goto L_0028aea4;
L_0028ae98:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028ae64; }
L_0028aea4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028ae34; }
    r0 = 0x1u;
    r0 = __h18_call_002eff60(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001d12b0(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    goto L_0028b934;
L_0028aed0:;
    r0 = (~(0x0u));
    _cfg_wr16((r4 + 0x38u), r0);
    _cfg_wr32((r4 + 0xb34u), r0);
    _cfg_wr32((r4 + 0xb38u), r0);
    _cfg_wr8((r4 + 0xb40u), r0);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0xb41u), r0);
    _cfg_wr32((r4 + 0xb3cu), r1);
    r0 = __h18_call_0026cc2c(r0, r1, r2, r3);
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    goto L_0028b4cc;
L_0028af00:;
    r0 = (~(0x0u));
    _cfg_wr16((r4 + 0x36u), r11);
    _cfg_wr16((r4 + 0x38u), r0);
    r0 = __h18_call_002e3684(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x42u));
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xc5u; }
    if (Z) { r0 = 0xc4u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028af38:;
    _cfg_wr16((r4 + 0x36u), r11);
    r12 = 0x0u;
    _cfg_wr16((r4 + 0x38u), r10);
    r10 = r12;
L_0028af48:;
    r2 = (r6) + (r12);
    r0 = 0x0u;
    r1 = 0x18u;
    r3 = (r2) + (0x9100u);
L_0028af58:;
    r2 = (r4) + ((r0 << 3u));
    r5 = _cfg_rd8s((r3 + 0x8u));
    r7 = _cfg_rd32((r2 + 0x738u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (Z) { r2 = (r2) + (0x700u); }
    if (Z) { _cfg_wr16((r2 + 0x3cu), r10); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028af58; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028af48; }
    r5 = 0x0u;
L_0028af8c:;
    r7 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r7 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028afb0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xfbu); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0028afb8; }
L_0028afb0:;
    r0 = 0x73cu;
    _cfg_wr16((r0 + r7), r10);
L_0028afb8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028af8c; }
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x9u, N, Z, C, V); }
    r7 = 0x0u;
    if (!Z) { r7 = ((r11) & 0xFFFFu); }
    if (Z) { goto L_0028b024; }
L_0028afd8:;
    (void)_cfg_sub_f(r8, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x6u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r8, 0x7u, N, Z, C, V); }
    if (Z) { goto L_0028aff0; }
L_0028afe8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b294; }
L_0028aff0:;
    r0 = r7;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd8((r0 + 0x35u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0028b064; }
    r1 = 0xau;
    _cfg_wr8((r4 + 0x35u), r9);
    _cfg_wr32((r4 + 0x20u), r1);
    r0 = __h18_call_0026ba2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028b024:;
    r0 = r11;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x62u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0028afd8; }
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    r7 = r0;
    _cfg_wr16((r4 + 0x36u), r0);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_0028b05c; }
    (void)_cfg_sub_f(r8, 0x9u, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (!Z) { goto L_0028afd8; }
L_0028b05c:;
    _cfg_wr8((r4 + 0x66cu), r0);
    goto L_0028afe8;
L_0028b064:;
    r0 = _cfg_rd32((r8 + 0x28u));
    r11 = 0x3u;
    r0 = (r0 << 23u);
    (void)_cfg_sub_f(r11, (r0 >> 28u), N, Z, C, V);
    if (Z) { goto L_0028b088; }
    r1 = 0x8u;
    (void)_cfg_sub_f(r1, (r0 >> 28u), N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x20u), r1); }
    if (!Z) { goto L_0028b090; }
L_0028b088:;
    r0 = 0xau;
    _cfg_wr32((r4 + 0x20u), r0);
L_0028b090:;
    r0 = _cfg_rd8((r8 + 0x23u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0028b0e8; }
    r0 = (r6) + (0x9100u);
    r3 = 0x1u;
    r1 = _cfg_rd8s((r0 + 0x8u));
    r2 = r7;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r4 + 0x679u), r10); }
    r1 = _cfg_rd8s((r0 + 0x9u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r4 + 0x67au), r10); }
    r0 = _cfg_rd8s((r0 + 0xau));
    r1 = (~(0x0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r4 + 0x67bu), r10); }
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0028b1d4; }
    goto L_0028b1a8;
L_0028b0e8:;
    r0 = _cfg_rd16s((r4 + 0x38u));
    r1 = 0x2u;
    _cfg_wr8((r4 + 0x66cu), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x678u), r10);
    if (N != V) { goto L_0028b160; }
    (void)_cfg_sub_f(r7, 0x7cu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x7du, N, Z, C, V); }
    if (Z) { r6 = (~(0x0u)); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_0028b160; }
L_0028b114:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r1 = _cfg_rd16s((r4 + 0x38u));
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r6 = r5; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028b114; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028b158; }
    r0 = (r4) + (r6);
    _cfg_wr8((r0 + 0x679u), r10);
    r0 = r6;
    r0 = __h18_call_0025452c(r0, r1, r2, r3);
L_0028b158:;
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
L_0028b160:;
    r0 = _cfg_rd32((r8 + 0x38u));
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_0028b240; }
L_0028b174:;
    r6 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r6 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028b198; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = 0x73cu; }
    if (!Z) { _cfg_wr16((r0 + r6), r10); }
L_0028b198:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b174; }
    goto L_0028b240;
L_0028b1a8:;
    _cfg_wr8((r4 + 0x678u), r10);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028b1d4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { _cfg_wr8((r4 + 0x678u), r9); }
L_0028b1d4:;
    r5 = 0x0u;
L_0028b1d8:;
    r1 = 0x9108u;
    r0 = (r6) + (r5);
    r3 = 0x1u;
    r2 = r7;
    r1 = _cfg_rd8s((r0 + r1));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr8((r0 + 0x679u), r10); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028b1d8; }
    r5 = 0x0u;
L_0028b210:;
    r0 = _cfg_rd16s((r4 + 0x38u));
    r6 = (r4) + ((r5 << 3u));
    r3 = 0x1u;
    r1 = _cfg_rd32((r6 + 0x738u));
    r2 = r7;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr16((r0 + r6), r10); }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b210; }
L_0028b240:;
    r0 = _cfg_rd32((r8 + 0x28u));
    r0 = (r0 << 23u);
    (void)_cfg_sub_f(r11, (r0 >> 28u), N, Z, C, V);
    if (!Z) { r1 = 0x8u; }
    if (!Z) { (void)_cfg_sub_f(r1, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { goto L_0028b268; }
    r0 = __h18_call_0026ba2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028b268:;
    r0 = _cfg_rd8((r4 + 0x42u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x800u); }
    if (!Z) { r0 = (r0) + (0x26cu); }
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x208u); }
    r0 = __h18_call_0026d3b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028b294:;
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    if (Z) { goto L_0028b2a4; }
    (void)_cfg_sub_f(r8, 0x9u, N, Z, C, V);
    if (!Z) { goto L_0028b4c0; }
L_0028b2a4:;
    r0 = (r6) + (0x9100u);
    r1 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r4 + 0x679u), r10); }
    r1 = _cfg_rd8s((r0 + 0x9u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r4 + 0x67au), r10); }
    r0 = _cfg_rd8s((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r11;
    if (N != V) { _cfg_wr8((r4 + 0x67bu), r10); }
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6au));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_0028b374; }
    r0 = 0xau;
    _cfg_wr32((r4 + 0x20u), r0);
    r2 = 0x1u;
    r1 = r11;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { _cfg_wr8((r4 + 0x678u), r10); }
L_0028b304:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r2 = 0x1u;
    r0 = _cfg_rd8s((r0 + 0x8u));
    r1 = r11;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr8((r0 + 0x679u), r10); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028b304; }
    r5 = 0x0u;
L_0028b338:;
    r2 = 0x1u;
    r6 = (r4) + ((r5 << 3u));
    r1 = r11;
    r0 = _cfg_rd32((r6 + 0x738u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr16((r0 + r6), r10); }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b338; }
    r0 = __h18_call_0020592c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028b374:;
    r2 = 0x1u;
    r1 = r11;
    r0 = (~(0x0u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { _cfg_wr8((r4 + 0x678u), r10); }
L_0028b390:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r2 = 0x1u;
    r0 = _cfg_rd8s((r0 + 0x8u));
    r1 = r11;
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr8((r0 + 0x679u), r10); }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028b390; }
    r5 = 0x0u;
L_0028b3c4:;
    r2 = 0x1u;
    r6 = (r4) + ((r5 << 3u));
    r1 = r11;
    r0 = _cfg_rd32((r6 + 0x738u));
    r0 = __h18_call_0026c97c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x73cu; }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr16((r0 + r6), r10); }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b3c4; }
    r1 = _cfg_rd8((r4 + 0x42u));
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x800u); }
    if (!Z) { r0 = (r0) + (0x26cu); }
    if (Z) { r0 = (r4) + (0x800u); }
    r1 = 0x0u;
    if (Z) { r0 = (r0) + (0x208u); }
    r0 = __h18_call_0026d64c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b4c0;
L_0028b424:;
    r8 = 0x0u;
    r0 = 0x8u;
    _cfg_wr8((r4 + 0x678u), r8);
    r5 = r8;
    _cfg_wr32((r4 + 0x20u), r0);
L_0028b438:;
    r0 = (r6) + (r5);
    r7 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r7 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028b470; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { goto L_0028b470; }
    r0 = _cfg_rd8s((r7 + 0x8u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0028b478; }
L_0028b470:;
    r0 = (r4) + (r5);
    _cfg_wr8((r0 + 0x679u), r8);
L_0028b478:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028b438; }
    r5 = 0x0u;
L_0028b488:;
    r6 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r6 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028b4ac; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xfdu); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0028b4b4; }
L_0028b4ac:;
    r0 = 0x73cu;
    _cfg_wr16((r0 + r6), r8);
L_0028b4b4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b488; }
L_0028b4c0:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_0028b934; }
L_0028b4cc:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b6cc; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x26cu);
    r7 = r0;
    r6 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r2 = r0;
    r3 = _cfg_rd32((r4 + 0x2cu));
    r1 = r5;
    r0 = 0x0u;
    r0 = __h18_call_001a7c38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0028b934; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r8 = 0x43dcf0u; }
    if (!Z) { r6 = 0x43dcf0u; }
    if (Z) { r0 = _cfg_rd32(r8); }
    if (!Z) { r0 = _cfg_rd32(r6); }
    if (!Z) { goto L_0028b600; }
L_0028b538:;
    r1 = _cfg_asr32(r5, 31u);
    r1 = (r5) + ((r1 >> 30u));
    r2 = (r1) & ~(0x3u);
    r1 = _cfg_add_f(r9, _cfg_asr32(r1, 2u), N, Z, C, V);
    r2 = (r5) - (r2);
    if (Z) { goto L_0028b5a4; }
    r1 = (r1 << 2u);
    r1 = (r1) - (0x4u);
    r2 = (r2) + (r1);
    r1 = (r0) + ((r2 << 3u));
    r1 = (r1) + (0x700u);
    r1 = _cfg_rd16((r1 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b5b4; }
L_0028b570:;
    r0 = _cfg_asr32(r5, 31u);
    r6 = (r5) + ((r0 >> 30u));
    r0 = (r6) & ~(0x3u);
    r1 = (r5) - (r0);
    r0 = r7;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = (r9) + (_cfg_asr32(r6, 2u));
    r0 = r7;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0028b5c0; }
    goto L_0028b934;
L_0028b5a4:;
    r1 = (r0) + (r2);
    r1 = _cfg_rd8((r1 + 0x678u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028b570; }
L_0028b5b4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b538; }
L_0028b5c0:;
    r0 = _cfg_rd32(r8);
    r1 = 0x0u;
L_0028b5c8:;
    r3 = r1;
    r2 = (r0) + (r1);
    r2 = _cfg_rd8((r2 + 0x678u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b5f0; }
    r0 = r7;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    goto L_0028b6a4;
L_0028b5f0:;
    r1 = (r3) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028b5c8; }
    goto L_0028b934;
L_0028b600:;
    r1 = (r0) + (r5);
    r2 = r5;
    r1 = _cfg_rd8((r1 + 0x678u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b63c; }
    r1 = r2;
    r0 = r7;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0028b648; }
    goto L_0028b934;
L_0028b63c:;
    r5 = (r2) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028b600; }
L_0028b648:;
    r1 = _cfg_rd32(r6);
    r0 = 0x0u;
L_0028b650:;
    r2 = _cfg_asr32(r0, 31u);
    r2 = (r0) + ((r2 >> 30u));
    r12 = (r2) & ~(0x3u);
    r3 = _cfg_add_f(r9, _cfg_asr32(r2, 2u), N, Z, C, V);
    r2 = (r0) - (r12);
    if (Z) { goto L_0028b6ac; }
    r3 = (r3 << 2u);
    r3 = (r3) - (0x4u);
    r2 = (r2) + (r3);
    r2 = (r1) + ((r2 << 3u));
    r2 = (r2) + (0x700u);
    r2 = _cfg_rd16((r2 + 0x3cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b6bc; }
L_0028b688:;
    r1 = _cfg_asr32(r0, 31u);
    r5 = (r0) + ((r1 >> 30u));
    r1 = (r5) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r7;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = (r9) + (_cfg_asr32(r5, 2u));
L_0028b6a4:;
    r0 = r7;
    goto L_0028b9e8;
L_0028b6ac:;
    r2 = (r2) + (r1);
    r2 = _cfg_rd8((r2 + 0x678u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028b688; }
L_0028b6bc:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b650; }
    goto L_0028b934;
L_0028b6cc:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x208u);
    r8 = r0;
    r6 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r2 = r0;
    r3 = _cfg_rd32((r4 + 0x2cu));
    r1 = r5;
    r0 = 0x0u;
    r0 = __h18_call_001a7c38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0028b934; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r6 = 0x43dcf0u; }
    if (!Z) { r0 = _cfg_rd32(r6); }
    if (!Z) { goto L_0028b848; }
    r7 = 0x43dcf0u;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r3 = 0x0u;
    r0 = _cfg_rd32(r7);
    r2 = (r1) + ((r1 << 1u));
L_0028b738:;
    r1 = _cfg_asr32(r5, 31u);
    r1 = (r5) + ((r1 >> 30u));
    r6 = (r1) & ~(0x3u);
    r12 = _cfg_add_f(r9, _cfg_asr32(r1, 2u), N, Z, C, V);
    r1 = (r5) - (r6);
    r1 = (r1) + ((r2 << 2u));
    if (Z) { goto L_0028b7b4; }
    r12 = (r12 << 2u);
    r12 = (r12) - (0x4u);
    r1 = (r1) + (r12);
    r1 = (r0) + ((r1 << 3u));
    r1 = (r1) + (0x700u);
    r1 = _cfg_rd16((r1 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b7c4; }
L_0028b774:;
    r0 = (r5) + ((r2 << 2u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N == V) { goto L_0028b7d4; }
    r0 = _cfg_asr32(r5, 31u);
    _cfg_wr32((r4 + 0x2cu), r3);
    r6 = (r5) + ((r0 >> 30u));
    r0 = (r6) & ~(0x3u);
    r1 = (r5) - (r0);
    r0 = r8;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = (r9) + (_cfg_asr32(r6, 2u));
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b800;
L_0028b7b4:;
    r1 = (r1) + (r0);
    r1 = _cfg_rd8((r1 + 0x678u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028b774; }
L_0028b7c4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b738; }
    goto L_0028b808;
L_0028b7d4:;
    r0 = (r0) - (0xcu);
    _cfg_wr32((r4 + 0x2cu), r9);
    r1 = _cfg_asr32(r0, 31u);
    r6 = (r0) + ((r1 >> 30u));
    r1 = (r6) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r8;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = (r9) + (_cfg_asr32(r6, 2u));
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
L_0028b800:;
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b934; }
L_0028b808:;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
L_0028b810:;
    r3 = r1;
    r2 = (r0) + (r1);
    r2 = _cfg_rd8((r2 + 0x678u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b838; }
    r0 = r8;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    goto L_0028b9e4;
L_0028b838:;
    r1 = (r3) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028b810; }
    goto L_0028b934;
L_0028b848:;
    r1 = (r0) + (r5);
    r1 = _cfg_rd8((r1 + 0x678u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b880; }
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0028b88c; }
    goto L_0028b934;
L_0028b880:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028b848; }
L_0028b88c:;
    r5 = _cfg_rd32(r6);
    r7 = 0x0u;
    r2 = r7;
L_0028b898:;
    r0 = _cfg_asr32(r7, 31u);
    r0 = (r7) + ((r0 >> 30u));
    r1 = (r0) & ~(0x3u);
    r0 = _cfg_add_f(r9, _cfg_asr32(r0, 2u), N, Z, C, V);
    r1 = (r7) - (r1);
    if (Z) { goto L_0028b918; }
    r0 = (r0 << 2u);
    r0 = (r0) - (0x4u);
    r0 = (r0) + (r1);
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028b928; }
L_0028b8d0:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r7, 0xcu, N, Z, C, V);
    if (N == V) { goto L_0028b9b8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x2cu), r2); }
    if (Z) { goto L_0028b958; }
L_0028b8e8:;
    r0 = _cfg_asr32(r7, 31u);
    r5 = (r7) + ((r0 >> 30u));
    r0 = (r5) & ~(0x3u);
    r1 = (r7) - (r0);
    r0 = r8;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = (r9) + (_cfg_asr32(r5, 2u));
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028b934;
L_0028b918:;
    r0 = (r5) + (r1);
    r0 = _cfg_rd8((r0 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028b8d0; }
L_0028b928:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b898; }
L_0028b934:;
    /* nop/hint */
    r0 = __h18_call_0026cad4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (!Z) { goto L_0028ba50; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    r1 = 0x1u;
    return __h18_call_002935ec(r0, r1, r2, r3);
L_0028b958:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr32((r5 + 0x2cu), r0);
    r0 = (r5) + (0x180u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r6 = 0x0u;
L_0028b978:;
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r5) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028b978; }
    r6 = 0x0u;
L_0028b998:;
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r5) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028b998; }
    goto L_0028b8e8;
L_0028b9b8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x2cu), r9); }
    if (Z) { goto L_0028b9f0; }
L_0028b9c4:;
    r0 = (r7) - (0xcu);
    r1 = _cfg_asr32(r0, 31u);
    r5 = (r0) + ((r1 >> 30u));
    r1 = (r5) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r8;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = (r9) + (_cfg_asr32(r5, 2u));
L_0028b9e4:;
    r0 = r8;
L_0028b9e8:;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    goto L_0028b934;
L_0028b9f0:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr32((r5 + 0x2cu), r0);
    r0 = (r5) + (0x180u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r6 = 0x0u;
L_0028ba10:;
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r5) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028ba10; }
    r6 = 0x0u;
L_0028ba30:;
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r5) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028ba30; }
    goto L_0028b9c4;
L_0028ba50:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
void Camp_Calc(void* p) { __h18_lift_0028ab8c(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0u, 0u, 0u); }
// DECOMP_FUNC(0x0028ba60, 1608)


//
extern "C" u32 __h18_lift_0028ba60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PartyPanel_DrawAndCalc");
extern "C" u32 __h18_lift_0028ba60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r7 = 0x1u;
    r6 = 0x43dcf0u;
    r8 = 0x17f8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028bab0; }
    r1 = (r8) + (0xe0u);
    r0 = (0x28ba94u) + (0x374u);
    r0 = r0;
    r1 = 0x100u;
    r3 = r8;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
L_0028bab0:;
    r5 = r0;
    r1 = r8;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x40u));
    r2 = 0x1c3ed4u;
    r1 = 0x212438u;
    _cfg_wr8((r5 + 0x42u), r0);
    r8 = 0x0u;
    r10 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = r8;
    r2 = r8;
    r1 = 0x1u;
    r0 = (0x28bafcu) + (0x350u);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r1 = 0x21243cu;
    _cfg_wr32(r5, r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xe6u;
    r0 = (0x28bb20u) + (0x33cu);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r0);
    r2 = 0x1u;
    r1 = (r5) + (0xcu);
    r0 = (0x28bb38u) + (0x330u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = (r5) + (0x10u);
    r0 = (0x28bb48u) + (0x334u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028c2a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028bb80; }
    r0 = 0x1u;
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028bb88;
L_0028bb80:;
    r0 = 0x0u;
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
L_0028bb88:;
    r1 = r9;
    r0 = 0x180u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_003c9ebc(r0, r1, r2, r3); }
    r1 = 0x115cu;
    _cfg_wr32((r1 + r5), r0);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x142u), r1);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = r9;
    r0 = 0x54u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    r0 = r0;
    r4 = (r5) + (0x400u);
    r4 = (r4) + (0x2c8u);
    r1 = 0x0u;
    _cfg_wr32((r5 + 0x6c8u), r0);
    _cfg_wr8((r0 + 0x20u), r1);
    r0 = _cfg_rd32(r4);
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x34u), r1);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_00269ee0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0028bc04:;
    r0 = 0x54u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    r0 = r0;
    r1 = (r5) + ((r4 << 2u));
    _cfg_wr32((r1 + 0x6ccu), r0);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x21u), r1);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028bc04; }
    r4 = 0x0u;
L_0028bc38:;
    r0 = 0x54u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    r0 = r0;
    r1 = (r5) + ((r4 << 2u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    _cfg_wr32((r1 + 0x6d8u), r0);
    if (N != V) { goto L_0028bc38; }
    r0 = __h18_call_0026bed8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r9 = (~(0x0u));
    r0 = (r4) + (0x48u);
    _cfg_wr16((r4 + 0x36u), r8);
    _cfg_wr16((r4 + 0x38u), r9);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x402b60u;
    r0 = 0x1f8u;
    r2 = 0x18u;
    r3 = (r1) - (0x18u);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x14u), r1);
    r12 = 0x3cu;
    r3 = (r3) - (0x3cu);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x18u), r0);
    r2 = 0x6cu;
    r1 = (r3) - (0x6cu);
    r0 = (r4) + (0x48u);
    _cfg_wr32((sp + 0xcu), r8);
    _cfg_wr32((sp + 0x10u), r8);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r10 = 0x6au;
    r3 = (r4) + (0x48u);
    s[0] = s[16];
    r2 = 0x24u;
    r1 = 0x19u;
    r0 = (r4) + (0x68u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x68u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x48u);
    r2 = 0x25u;
    r1 = 0x19u;
    r0 = (r4) + (0xf4u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xf4u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x48u);
    r2 = 0x0u;
    r1 = 0x19u;
    r0 = (r4) + (0x180u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x48u);
    r2 = 0x0u;
    r1 = 0x19u;
    r0 = (r4) + (0x20cu);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x20cu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r5 = 0x0u;
L_0028bd70:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = (r4) + (0x48u);
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x0u;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x298u);
    r1 = 0x19u;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x298u);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028bd70; }
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xc8u);
    r3 = (r4) + (0x48u);
    r2 = 0x0u;
    r1 = 0x19u;
    r5 = r0;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028be9c; }
    r1 = 0x6u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028bea8;
L_0028be9c:;
    r1 = 0x4u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_0028bea8:;
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r6 = 0xc9u;
    r0 = (r0) + (0x154u);
    r3 = (r4) + (0x48u);
    r2 = 0x3e8u;
    r1 = 0x19u;
    r5 = r0;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x48u);
    r2 = 0x3e8u;
    r1 = 0x19u;
    r0 = (r4) + (0x5e0u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = (r4) + (0x5e0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r3 = 0x4u;
    r0 = (r4) + (0x800u);
    r2 = 0x1u;
    r1 = r3;
    r0 = (r0) + (0xdcu);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r1 = _cfg_rd8((r6 + 0x10bu));
    _cfg_logic_f((r1) & (0x3u), N, Z);
    r5 = (r1 >> 2u);
    if (!Z) { r5 = (r5) + (0x1u); }
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (C) { goto L_0028bf94; }
    r3 = 0x4u;
    r2 = r5;
    r0 = (r4) + (0x940u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd8((r6 + 0x10bu));
    r3 = 0x4u;
    r2 = (r5) + (0x1u);
    r1 = (r0) + (0x4u);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x208u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028bfe0;
L_0028bf94:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028c064; }
    r1 = (r1) - (0xcu);
    r3 = 0x4u;
    r2 = 0x3u;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd8((r6 + 0x10bu));
    r3 = 0x4u;
    r2 = r3;
    r1 = (r0) - (0x8u);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x208u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_0028bfe0:;
    r0 = (r4) + (0x800u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r1 = _cfg_rd8((r6 + 0x10bu));
    r3 = 0x4u;
    r2 = r5;
    r0 = (r0) + (0x1a4u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd8((r6 + 0x10bu));
    r3 = 0x4u;
    r2 = (r5) + (0x1u);
    r1 = (r0) + (0x4u);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x26cu);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r2 = 0x6u;
    r3 = 0x1u;
    r1 = r2;
    r0 = (r4) + (0xad0u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x670u), r9);
    _cfg_wr32((r4 + 0x674u), r9);
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    r0 = 0x6bcu;
    _cfg_wr16((r0 + r4), r8);
    _cfg_wr8((r4 + 0x44u), r8);
    sp = (sp) + (0x20u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0028c064:;
    r3 = 0x4u;
    r2 = 0x3u;
    r1 = 0xcu;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r3 = 0x4u;
    r0 = (r4) + (0x800u);
    r2 = r3;
    r1 = 0x10u;
    r0 = (r0) + (0x208u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028bfe0;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
// DECOMP_FUNC(0x002e2454, 764)
void* GauntletAppMenu_Init() {
    static constexpr u32 kWorkSize = 0x534;
    static constexpr u32 kFlagIds[4] = {0x520, 0x521, 0x526, 0x527};

    GauntletAppMenuWork* work = g_GauntletAppMenuWork;
    if (work == nullptr) {
        work = static_cast<GauntletAppMenuWork*>(
            ui::AsdMem_Alloc(0x100, 0x100, 0, kWorkSize, 1));
        g_GauntletAppMenuWork = work;
    }
    ui::AsdMem_Zero(work, kWorkSize);

    auto* const raw = reinterpret_cast<u8*>(work);
    void* const calc_task = ui::AsdTask_CreateCalc(
        "GauntletApp CALC", 1, 0, 0, func_00329410,
        reinterpret_cast<void*>(&engine_func_00330024), 0);
    *reinterpret_cast<void**>(raw + 0x00) = calc_task;
    *reinterpret_cast<void**>(raw + 0x04) = ui::AsdTask_CreateDraw(
        "GauntletApp DDRAW", 0xE6, 0, 0, ui_func_0032b070, 0, 0, calc_task);

    for (s32 idx = 0; idx < 4; ++idx) {
        if (script_vm_func_002c0ba8(kFlagIds[idx]) != 0) {
            raw[0x2B4 + idx] = 1;
        }
    }

    camp_func_002488a8(work, 0);
    camp_func_002976ac(0x0D);
    void* const tbl = Tbb_GetGlobalSubTable(0x0D, 0);
    *reinterpret_cast<void**>(raw + 0x2AC) = Tbb_GetPayloadData(tbl);
    *reinterpret_cast<u32*>(raw + 0x2B0) = Tbb_GetRowCount(tbl);

    void* const group = raw + 0x2B8;
    camp_func_002c3344(group);
    const u32 tbl_addr =
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(&g_GauntletAppMenuTable_00402994));
    camp_func_002c32f8(group, tbl_addr - 0x54, 0x24, tbl_addr - 0x30,
                       0x30, 0, 0, 0, 0, tbl_addr, 0xC4);

    camp_func_002bdb2c(raw + 0x2D8, 0x1D, 0, group, 0xC9, 1.0f);
    camp_func_002bdac0(raw + 0x2D8, 0, 0);
    camp_func_002bdb2c(raw + 0x364, 0x1D, 0, group, 0xC9, 1.0f);
    camp_func_002bf030(raw + 0x364, 0);
    camp_func_002bdb2c(raw + 0x3F0, 0x1D, 0, group, 0xC9, 1.0f);
    camp_func_002bdac0(raw + 0x3F0, 2, 0);
    camp_func_002bdb2c(raw + 0x47C, 0x1D, 0x59F, group, 0xB5, 1.0f);
    *reinterpret_cast<u16*>(raw + 0x47C + 0x3A) = 2;
    camp_func_002bf030(raw + 0x47C, 1);

    void* const mbm = script_vm_func_002c5e2c("camp/gauntletApp.mbm");
    *reinterpret_cast<void**>(raw + 0x528) = mbm;
    void* const bf = script_vm_func_002c5e2c("camp/gauntletApp.bf");
    *reinterpret_cast<void**>(raw + 0x52C) = bf;
    *reinterpret_cast<void**>(raw + 0x530) = scrScriptProcess_func_002972f8(bf, mbm);

    return *reinterpret_cast<void**>(raw + 0x00);
}

} // namespace smt4::camp
