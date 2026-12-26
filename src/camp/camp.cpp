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
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
__attribute__((naked)) void Camp_Calc(void*)
{
    asm volatile(
        ".word 0xE92D5FF0, 0xE1A08000, 0xE1A0A002, 0xE1A0B001\n"
        ".word 0xE59F0EB0, 0xE5904000, 0xEB007797, 0xE1A06000\n"
        ".word 0xE2840B01, 0xE3A02001, 0xE3A01004, 0xE2800F9E\n"
        ".word 0xE5C4866C, 0xEB00E622, 0xE3A00000, 0xE1A01000\n"
        ".word 0xE3A09001, 0xE0842180, 0xE2800001, 0xE2822C07\n"
        ".word 0xE0843180, 0xE2833C07, 0xE2811002, 0xE1C293BC\n"
        ".word 0xE3510018, 0xE2800001, 0xE1C393BC, 0xBAFFFFF4\n"
        ".word 0xE3A05000, 0xE3A01000, 0xE0847105, 0xE59706C8\n"
        ".word 0xE5C01025, 0xE59706C8, 0xE3A01000, 0xE5C01027\n"
        ".word 0xE59706C8, 0xE3A01000, 0xE5C01026, 0xE3A02000\n"
        ".word 0xE59706C8, 0xE1A01002, 0xEB002093, 0xE2855001\n"
        ".word 0xE3550004, 0xBAFFFFEE, 0xE3A05000, 0xE3A01000\n"
        ".word 0xE0847105, 0xE59706D8, 0xE5C01025, 0xE59706D8\n"
        ".word 0xE3A01000, 0xE5C01027, 0xE59706D8, 0xE3A01000\n"
        ".word 0xE5C01026, 0xE3A02000, 0xE59706D8, 0xE1A01002\n"
        ".word 0xEB002081, 0xE2855001, 0xE3550018, 0xBAFFFFEE\n"
        ".word 0xE3580011, 0x379FF108, 0xEA000209, 0x0028ACDC\n"
        ".word 0x0028ACF4, 0x0028AD34, 0x0028ADE8, 0x0028AD34\n"
        ".word 0x0028AF38, 0x0028AF38, 0x0028AF38, 0x0028AF38\n"
        ".word 0x0028AF38, 0x0028AED0, 0x0028AF00, 0x0028ADDC\n"
        ".word 0x0028ADDC, 0x0028ADDC, 0x0028AD34, 0x0028B424\n"
        ".word 0xE3A00000, 0xE5849020, 0xEB004F8A, 0xE320F000\n"
        ".word 0xE320F000, 0xEA0001F2, 0xE3A00000, 0xE1A01000\n"
        ".word 0xE1A02000, 0xE5840678, 0xE0843181, 0xE2811001\n"
        ".word 0xE2833C07, 0xE084C181, 0xE28CCC07, 0xE2822002\n"
        ".word 0xE1C303BC, 0xE3520018, 0xE2811001, 0xE1CC03BC\n"
        ".word 0xBAFFFFF4, 0xEAFFFFE9, 0xE3A0A000, 0xE3E00000\n"
        ".word 0xE1C403B8, 0xE1A0500A, 0xE5C4A678, 0xE0847185\n"
        ".word 0xE5970738, 0xE3500000, 0xBA00000A, 0xEB007721\n"
        ".word 0xE358000F, 0xE320F000, 0x0A000002, 0xE1D014B4\n"
        ".word 0xE3110002, 0x1A000003, 0xE1D004B4, 0xE3100B01\n"
        ".word 0x03100004, 0x0A000001, 0xE59F0CCC, 0xE180A0B7\n"
        ".word 0xE2855001, 0xE3550018, 0xBAFFFFEB, 0xE3A0C000\n"
        ".word 0xE086200C, 0xE3A00000, 0xE3A01018, 0xE2823C91\n"
        ".word 0xE0842180, 0xE1D370D8, 0xE5925738, 0xE2800001\n"
        ".word 0xE1570005, 0x02822C07, 0x01C2A3BC, 0xE2511001\n"
        ".word 0x1AFFFFF6, 0xE28CC001, 0xE35C0003, 0xBAFFFFEF\n"
        ".word 0xE3A00008, 0xE5840020, 0xEA0001B8, 0xE3A05000\n"
        ".word 0xE584B670, 0xE1A09005, 0xE1C4A3B8, 0xE0847185\n"
        ".word 0xE5970738, 0xE3500000, 0xBA000004, 0xEB0076F5\n"
        ".word 0xE1D004B4, 0xE3C00CFB, 0xE3D000F9, 0x0A000001\n"
        ".word 0xE59F0C34, 0xE18090B7, 0xE2855001, 0xE3550018\n"
        ".word 0xBAFFFFF1, 0xE3A07000, 0xE5940670, 0xE2400001\n"
        ".word 0xE1500007, 0x0A000017, 0xE0860007, 0xE2800C91\n"
        ".word 0xE1D000D8, 0xE3500000, 0xBA000012, 0xEB0076E1\n"
        ".word 0xE1A08000, 0xE3A05000, 0xE0840185, 0xE5900738\n"
        ".word 0xE3500000, 0xBA000008, 0xEB0076DA, 0xE1D014B6\n"
        ".word 0xE1D804B6, 0xE1510000, 0x1A000003, 0xE0840185\n"
        ".word 0xE2800C07, 0xE1C093BC, 0xEA000002, 0xE2855001\n"
        ".word 0xE3550018, 0xBAFFFFEF, 0xE2877001, 0xE3570003\n"
        ".word 0xBAFFFFE0, 0xE3A00001, 0xEB019429, 0xE320F000\n"
        ".word 0xE320F000, 0xEBFD18FA, 0xE3A00006, 0xE5840020\n"
        ".word 0xEA000298, 0xE3E00000, 0xE1C403B8, 0xE5840B34\n"
        ".word 0xE5840B38, 0xE5C40B40, 0xE3A01000, 0xE5C40B41\n"
        ".word 0xE5841B3C, 0xEBFF874D, 0xE3A00008, 0xE5840020\n"
        ".word 0xEA000172, 0xE3E00000, 0xE1C4B3B6, 0xE1C403B8\n"
        ".word 0xEB0161DC, 0xE5D41042, 0xE3A00008, 0xE5840020\n"
        ".word 0xE3510000, 0x13A000C5, 0x03A000C4, 0xEB00B712\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000161, 0xE1C4B3B6\n"
        ".word 0xE3A0C000, 0xE1C4A3B8, 0xE1A0A00C, 0xE086200C\n"
        ".word 0xE3A00000, 0xE3A01018, 0xE2823C91, 0xE0842180\n"
        ".word 0xE1D350D8, 0xE5927738, 0xE2800001, 0xE1550007\n"
        ".word 0x02822C07, 0x01C2A3BC, 0xE2511001, 0x1AFFFFF6\n"
        ".word 0xE28CC001, 0xE35C0003, 0xBAFFFFEF, 0xE3A05000\n"
        ".word 0xE0847185, 0xE5970738, 0xE3500000, 0xBA000004\n"
        ".word 0xEB007690, 0xE1D004B4, 0xE3C00CFB, 0xE3D000FB\n"
        ".word 0x0A000001, 0xE59F0AA0, 0xE180A0B7, 0xE2855001\n"
        ".word 0xE3550018, 0xBAFFFFF1, 0xE3580008, 0x13580009\n"
        ".word 0xE3A07000, 0x16FF707B, 0x0A000012, 0xE3580005\n"
        ".word 0x13580006, 0x13580007, 0x0A000001, 0xE3570000\n"
        ".word 0x0A0000A8, 0xE1A00007, 0xEB008CFD, 0xE1A08000\n"
        ".word 0xE5D00035, 0xE3100008, 0x0A000016, 0xE3A0100A\n"
        ".word 0xE5C49035, 0xE5841020, 0xEBFF8284, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000126, 0xE1A0000B, 0xEB00A609\n"
        ".word 0xE3500000, 0x11D006B2, 0x13500000, 0x0AFFFFE6\n"
        ".word 0xE3580008, 0xE1A07000, 0xE1C403B6, 0x03A00005\n"
        ".word 0x0A000002, 0xE3580009, 0x03A00006, 0x1AFFFFDE\n"
        ".word 0xE5C4066C, 0xEAFFFFE0, 0xE5980028, 0xE3A0B003\n"
        ".word 0xE1A00B80, 0xE15B0E20, 0x0A000003, 0xE3A01008\n"
        ".word 0xE1510E20, 0x15841020, 0x1A000001, 0xE3A0000A\n"
        ".word 0xE5840020, 0xE5D80023, 0xE3500007, 0x0A000012\n"
        ".word 0xE2860C91, 0xE3A03001, 0xE1D010D8, 0xE1A02007\n"
        ".word 0xE3510000, 0xB5C4A679, 0xE1D010D9, 0xE3510000\n"
        ".word 0xB5C4A67A, 0xE1D000DA, 0xE3E01000, 0xE3500000\n"
        ".word 0xB5C4A67B, 0xE1D403F8, 0xEBFF85F9, 0xE3500001\n"
        ".word 0xE320F000, 0x1A00003B, 0xEA00002F, 0xE1D403F8\n"
        ".word 0xE3A01002, 0xE5C4166C, 0xE3500000, 0xE5C4A678\n"
        ".word 0xBA000017, 0xE357007C, 0x1357007D, 0x03E06000\n"
        ".word 0x03A05000, 0x1A000012, 0xE320F000, 0xEB00763A\n"
        ".word 0xE0800005, 0xE2800C91, 0xE1D413F8, 0xE1D000D8\n"
        ".word 0xE1500001, 0x01A06005, 0xE2855001, 0xE3550003\n"
        ".word 0xBAFFFFF4, 0xE3560000, 0xBA000003, 0xE0840006\n"
        ".word 0xE5C0A679, 0xE1A00006, 0xEBFF24F4, 0xE1D403F8\n"
        ".word 0xEB007620, 0xE5980038, 0xE200007F, 0xE3500001\n"
        ".word 0x13A05000, 0x0A000032, 0xE0846185, 0xE5960738\n"
        ".word 0xE3500000, 0xBA000004, 0xEB007616, 0xE1D004B4\n"
        ".word 0xE3100002, 0x159F08C0, 0x1180A0B6, 0xE2855001\n"
        ".word 0xE3550018, 0xBAFFFFF3, 0xEA000025, 0xE5C4A678\n"
        ".word 0xEB0022B9, 0xE3500000, 0xE320F000, 0x0A000005\n"
        ".word 0xEB0022B5, 0xE2800B11, 0xE28000A8, 0xE5900000\n"
        ".word 0xE3100402, 0x15C49678, 0xE3A05000, 0xE59F187C\n"
        ".word 0xE0860005, 0xE3A03001, 0xE1A02007, 0xE19010D1\n"
        ".word 0xE1D403F8, 0xEBFF85B2, 0xE3500001, 0x00840005\n"
        ".word 0xE2855001, 0x05C0A679, 0xE3550003, 0xBAFFFFF2\n"
        ".word 0xE3A05000, 0xE1D403F8, 0xE0846185, 0xE3A03001\n"
        ".word 0xE5961738, 0xE1A02007, 0xEBFF85A5, 0xE3500001\n"
        ".word 0x059F0824, 0xE2855001, 0x0180A0B6, 0xE3550018\n"
        ".word 0xBAFFFFF3, 0xE5980028, 0xE1A00B80, 0xE15B0E20\n"
        ".word 0x13A01008, 0x11510E20, 0x1A000003, 0xEBFF81F3\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000095, 0xE5D40042\n"
        ".word 0xE3A01000, 0xE3500000, 0x12840B02, 0x12800F9B\n"
        ".word 0x02840B02, 0x02800F82, 0xEBFF8849, 0xE320F000\n"
        ".word 0xE320F000, 0xEA00008A, 0xE3580008, 0x0A000001\n"
        ".word 0xE3580009, 0x1A000086, 0xE2860C91, 0xE1D010D8\n"
        ".word 0xE3510000, 0xB5C4A679, 0xE1D010D9, 0xE3510000\n"
        ".word 0xB5C4A67A, 0xE1D000DA, 0xE3500000, 0xE1A0000B\n"
        ".word 0xB5C4A67B, 0xEB00A55F, 0xE5D0006A, 0xE3100080\n"
        ".word 0x0A000024, 0xE3A0000A, 0xE5840020, 0xE3A02001\n"
        ".word 0xE1A0100B, 0xE3E00000, 0xEBFF85A0, 0xE3500001\n"
        ".word 0xE3A05000, 0x05C4A678, 0xE0860005, 0xE2800C91\n"
        ".word 0xE3A02001, 0xE1D000D8, 0xE1A0100B, 0xEBFF8597\n"
        ".word 0xE3500001, 0x00840005, 0xE2855001, 0x05C0A679\n"
        ".word 0xE3550003, 0xBAFFFFF3, 0xE3A05000, 0xE3A02001\n"
        ".word 0xE0846185, 0xE1A0100B, 0xE5960738, 0xEBFF858B\n"
        ".word 0xE3500001, 0x059F0700, 0xE2855001, 0x0180A0B6\n"
        ".word 0xE3550018, 0xBAFFFFF4, 0xEBFDE970, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000052, 0xE3A02001, 0xE1A0100B\n"
        ".word 0xE3E00000, 0xEBFF857D, 0xE3500001, 0xE3A05000\n"
        ".word 0x05C4A678, 0xE0860005, 0xE2800C91, 0xE3A02001\n"
        ".word 0xE1D000D8, 0xE1A0100B, 0xEBFF8574, 0xE3500001\n"
        ".word 0x00840005, 0xE2855001, 0x05C0A679, 0xE3550003\n"
        ".word 0xBAFFFFF3, 0xE3A05000, 0xE3A02001, 0xE0846185\n"
        ".word 0xE1A0100B, 0xE5960738, 0xEBFF8568, 0xE3500001\n"
        ".word 0x059F0674, 0xE2855001, 0x0180A0B6, 0xE3550018\n"
        ".word 0xBAFFFFF4, 0xE5D41042, 0xE3A00008, 0xE5840020\n"
        ".word 0xE3510000, 0x12840B02, 0x12800F9B, 0x02840B02\n"
        ".word 0xE3A01000, 0x02800F82, 0xEBFF888C, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000026, 0xE3A08000, 0xE3A00008\n"
        ".word 0xE5C48678, 0xE1A05008, 0xE5840020, 0xE0860005\n"
        ".word 0xE2807C91, 0xE1D700D8, 0xE3500000, 0xBA000008\n"
        ".word 0xEB007564, 0xE1D004B4, 0xE3100B01, 0x1A000004\n"
        ".word 0xE1D700D8, 0xEB00755F, 0xE1D004B4, 0xE3100002\n"
        ".word 0x0A000001, 0xE0840005, 0xE5C08679, 0xE2855001\n"
        ".word 0xE3550003, 0xBAFFFFEC, 0xE3A05000, 0xE0846185\n"
        ".word 0xE5960738, 0xE3500000, 0xBA000004, 0xEB007551\n"
        ".word 0xE1D004B4, 0xE3C00CFB, 0xE3D000FD, 0x0A000001\n"
        ".word 0xE59F05A4, 0xE18080B6, 0xE2855001, 0xE3550018\n"
        ".word 0xBAFFFFF1, 0xE5940020, 0xE3500008, 0x1A000119\n"
        ".word 0xE5D40042, 0xE3500000, 0x0A00007C, 0xE2840B02\n"
        ".word 0xE2800F9B, 0xE1A07000, 0xE1A06000, 0xEB004DAE\n"
        ".word 0xE1A05000, 0xE1A00006, 0xEB004F53, 0xE1A02000\n"
        ".word 0xE594302C, 0xE1A01005, 0xE3A00000, 0xEBFC71CA\n"
        ".word 0xE3500000, 0xE320F000, 0x1A000106, 0xE5D4066C\n"
        ".word 0xE3A05000, 0xE3500004, 0x059F8528, 0x159F6524\n"
        ".word 0x05980000, 0x15960000, 0x1A000031, 0xE1A01FC5\n"
        ".word 0xE0851F21, 0xE3C12003, 0xE0991141, 0xE0452002\n"
        ".word 0x0A000014, 0xE1A01101, 0xE2411004, 0xE0822001\n"
        ".word 0xE0801182, 0xE2811C07, 0xE1D113BC, 0xE3510000\n"
        ".word 0x0A000010, 0xE1A00FC5, 0xE0856F20, 0xE3C60003\n"
        ".word 0xE0451000, 0xE1A00007, 0xEB004D73, 0xE0891146\n"
        ".word 0xE1A00007, 0xEB004E19, 0xE3550018, 0xE320F000\n"
        ".word 0xAA000007, 0xEA0000E3, 0xE0801002, 0xE5D11678\n"
        ".word 0xE3510000, 0x1AFFFFEE, 0xE2855001, 0xE3550018\n"
        ".word 0xBAFFFFDD, 0xE5980000, 0xE3A01000, 0xE1A03001\n"
        ".word 0xE0802001, 0xE5D22678, 0xE3520000, 0x0A000004\n"
        ".word 0xE1A00007, 0xEB004D5C, 0xE3A01000, 0xE320F000\n"
        ".word 0xEA00002C, 0xE2831001, 0xE3510004, 0xBAFFFFF2\n"
        ".word 0xEA0000CC, 0xE0801005, 0xE1A02005, 0xE5D11678\n"
        ".word 0xE3510000, 0x0A000009, 0xE1A01002, 0xE1A00007\n"
        ".word 0xEB004D4D, 0xE3A01000, 0xE1A00007, 0xEB004DF3\n"
        ".word 0xE3550004, 0xE320F000, 0xAA000003, 0xEA0000BD\n"
        ".word 0xE2825001, 0xE3550004, 0xBAFFFFED, 0xE5961000\n"
        ".word 0xE3A00000, 0xE1A02FC0, 0xE0802F22, 0xE3C2C003\n"
        ".word 0xE0993142, 0xE040200C, 0x0A000010, 0xE1A03103\n"
        ".word 0xE2433004, 0xE0822003, 0xE0812182, 0xE2822C07\n"
        ".word 0xE1D223BC, 0xE3520000, 0x0A00000C, 0xE1A01FC0\n"
        ".word 0xE0805F21, 0xE3C51003, 0xE0401001, 0xE1A00007\n"
        ".word 0xEB004D2D, 0xE0891145, 0xE1A00007, 0xEA0000CE\n"
        ".word 0xE0822001, 0xE5D22678, 0xE3520000, 0x1AFFFFF2\n"
        ".word 0xE2800001, 0xE3500018, 0xBAFFFFE1, 0xEA000099\n"
        ".word 0xE2840B02, 0xE2800F82, 0xE1A08000, 0xE1A06000\n"
        ".word 0xEB004D31, 0xE1A05000, 0xE1A00006, 0xEB004ED6\n"
        ".word 0xE1A02000, 0xE594302C, 0xE1A01005, 0xE3A00000\n"
        ".word 0xEBFC714D, 0xE3500000, 0xE320F000, 0x1A000089\n"
        ".word 0xE5D4066C, 0xE3A05000, 0xE3500004, 0x159F6334\n"
        ".word 0x15960000, 0x1A000048, 0xE59F7328, 0xE594102C\n"
        ".word 0xE3A03000, 0xE5970000, 0xE0812081, 0xE1A01FC5\n"
        ".word 0xE0851F21, 0xE3C16003, 0xE099C141, 0xE0451006\n"
        ".word 0xE0811102, 0x0A000017, 0xE1A0C10C, 0xE24CC004\n"
        ".word 0xE081100C, 0xE0801181, 0xE2811C07, 0xE1D113BC\n"
        ".word 0xE3510000, 0x0A000013, 0xE0850102, 0xE350000C\n"
        ".word 0xAA000014, 0xE1A00FC5, 0xE584302C, 0xE0856F20\n"
        ".word 0xE3C60003, 0xE0451000, 0xE1A00008, 0xEB004CEE\n"
        ".word 0xE0891146, 0xE1A00008, 0xEB004D94, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000012, 0xE0811000, 0xE5D11678\n"
        ".word 0xE3510000, 0x1AFFFFEB, 0xE2855001, 0xE3550018\n"
        ".word 0xBAFFFFD9, 0xEA00000C, 0xE240000C, 0xE584902C\n"
        ".word 0xE1A01FC0, 0xE0806F21, 0xE3C61003, 0xE0401001\n"
        ".word 0xE1A00008, 0xEB004CD8, 0xE0891146, 0xE1A00008\n"
        ".word 0xEB004D7E, 0xE3550018, 0xBA00004A, 0xE5970000\n"
        ".word 0xE3A01000, 0xE1A03001, 0xE0802001, 0xE5D22678\n"
        ".word 0xE3520000, 0x0A000004, 0xE1A00008, 0xEB004CCA\n"
        ".word 0xE3A01000, 0xE320F000, 0xEA00006A, 0xE2831001\n"
        ".word 0xE3510004, 0xBAFFFFF2, 0xEA00003A, 0xE0801005\n"
        ".word 0xE5D11678, 0xE3510000, 0x0A000009, 0xE1A01005\n"
        ".word 0xE1A00008, 0xEB004CBC, 0xE3A01000, 0xE1A00008\n"
        ".word 0xEB004D62, 0xE3550004, 0xE320F000, 0xAA000003\n"
        ".word 0xEA00002C, 0xE2855001, 0xE3550004, 0xBAFFFFEE\n"
        ".word 0xE5965000, 0xE3A07000, 0xE1A02007, 0xE1A00FC7\n"
        ".word 0xE0870F20, 0xE3C01003, 0xE0990140, 0xE0471001\n"
        ".word 0x0A000019, 0xE1A00100, 0xE2400004, 0xE0800001\n"
        ".word 0xE0850180, 0xE2800C07, 0xE1D003BC, 0xE3500000\n"
        ".word 0x0A000015, 0xE594002C, 0xE357000C, 0xAA000036\n"
        ".word 0xE3500001, 0x1584202C, 0x0A00001B, 0xE1A00FC7\n"
        ".word 0xE0875F20, 0xE3C50003, 0xE0471000, 0xE1A00008\n"
        ".word 0xEB004C95, 0xE0891145, 0xE1A00008, 0xEB004D3B\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000006, 0xE0850001\n"
        ".word 0xE5D00678, 0xE3500000, 0x1AFFFFE9, 0xE2877001\n"
        ".word 0xE3570018, 0xBAFFFFD8, 0xE320F000, 0xEBFF8465\n"
        ".word 0xE594001C, 0xE3500017, 0x1A000041, 0xE5940020\n"
        ".word 0xE8BD5FF0, 0xE3A01001, 0xEA001F24, 0xE595002C\n"
        ".word 0xE3A02000, 0xE3A01005, 0xE2200001, 0xE585002C\n"
        ".word 0xE2850D06, 0xEB00C852, 0xE3A06000, 0xE595102C\n"
        ".word 0xE0850106, 0xE59006C8, 0xEB002029, 0xE2866001\n"
        ".word 0xE3560004, 0xBAFFFFF8, 0xE3A06000, 0xE595102C\n"
        ".word 0xE0850106, 0xE59006D8, 0xEB002021, 0xE2866001\n"
        ".word 0xE3560018, 0xBAFFFFF8, 0xEAFFFFCB, 0xE3500000\n"
        ".word 0x1584902C, 0x0A00000A, 0xE247000C, 0xE1A01FC0\n"
        ".word 0xE0805F21, 0xE3C51003, 0xE0401001, 0xE1A00008\n"
        ".word 0xEB004C5D, 0xE0891145, 0xE1A00008, 0xEB004D03\n"
        ".word 0xEAFFFFD0, 0xE595002C, 0xE3A02000, 0xE3A01004\n"
        ".word 0xE2200001, 0xE585002C, 0xE2850D06, 0xEB00C82C\n"
        ".word 0xE3A06000, 0xE595102C, 0xE0850106, 0xE59006C8\n"
        ".word 0xEB002003, 0xE2866001, 0xE3560004, 0xBAFFFFF8\n"
        ".word 0xE3A06000, 0xE595102C, 0xE0850106, 0xE59006D8\n"
        ".word 0xEB001FFB, 0xE2866001, 0xE3560018, 0xBAFFFFF8\n"
        ".word 0xEAFFFFDC, 0xE8BD9FF0, 0x0043DCF0, 0x0000073C\n"
        ".word 0x00009108\n");
}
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
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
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
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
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
