#include "camp/camp_cec.h"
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

extern "C" u32 __h18_call_0024abfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024abfc"); // 0x0024abfc
extern "C" u32 __h18_call_0025487c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025487c"); // 0x0025487c
extern "C" u32 __h18_call_0026f018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f018"); // 0x0026f018
extern "C" u32 __h18_call_0026f084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f084"); // 0x0026f084
extern "C" u32 __h18_call_0026f174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f174"); // 0x0026f174
extern "C" u32 __h18_call_0026f474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f474"); // 0x0026f474
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bda00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bda00"); // 0x002bda00
extern "C" u32 __h18_call_002bda10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bda10"); // 0x002bda10
extern "C" u32 __h18_call_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_002bda1c"); // 0x002bda1c
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_00309db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecDraw_func_00309db8"); // 0x00309db8
extern "C" u32 __h18_call_0031b9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecDraw_func_0031b9ac"); // 0x0031b9ac



extern "C" u32 __h18_call_001a7f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a7f30"); // 0x001a7f30
extern "C" u32 __h18_call_002027dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("RunWin_Init"); // 0x002027dc
extern "C" u32 __h18_call_0024abfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024abfc"); // 0x0024abfc
extern "C" u32 __h18_call_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0"); // 0x00257bf0
extern "C" u32 __h18_call_002594cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002594cc"); // 0x002594cc
extern "C" u32 __h18_call_0026b7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7ec"); // 0x0026b7ec
extern "C" u32 __h18_call_0026f018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f018"); // 0x0026f018
extern "C" u32 __h18_call_0026f084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f084"); // 0x0026f084
extern "C" u32 __h18_call_0026f174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f174"); // 0x0026f174
extern "C" u32 __h18_call_0026f25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f25c"); // 0x0026f25c
extern "C" u32 __h18_call_0026f474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f474"); // 0x0026f474
extern "C" u32 __h18_call_0026f9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f9f4"); // 0x0026f9f4
extern "C" u32 __h18_call_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026fa70"); // 0x0026fa70
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002bcf34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bcf34"); // 0x002bcf34
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002d72c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d72c4"); // 0x002d72c4
extern "C" u32 __h18_call_00309db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecDraw_func_00309db8"); // 0x00309db8
extern "C" u32 __h18_call_0030a818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030a818"); // 0x0030a818
extern "C" u32 __h18_call_0031b9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecDraw_func_0031b9ac"); // 0x0031b9ac
extern "C" u32 __h18_call_0032fef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0032fef4"); // 0x0032fef4
extern "C" u32 __h18_call_0035a1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0035a1a0"); // 0x0035a1a0
extern "C" u32 __h18_call_0035a238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0035a238"); // 0x0035a238


namespace smt4::ui {
// Shared ComWin/RunWin constructor (src/ui/window.cpp); declared directly
// rather than pulling in the whole window header.
void RunWin_Init();                                                     // 0x002027DC
} // namespace smt4::ui

namespace smt4::camp {

CecEditWork* g_CecEditWork = nullptr;       // 0x0043DAD0
CecWork* g_CecWork = nullptr;               // 0x0043DAA8
CecViewWork* g_CecViewWork = nullptr;       // 0x0043DB10
CecSettingWork* g_CecSettingWork = nullptr; // 0x0043DAF8

// ---------------------------------------------------------------------------
// Observed call targets (addresses are the branch targets in code.bin)
// ---------------------------------------------------------------------------

extern "C" {
    // AsdMemory (c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp)
    void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);         // 0x002C4B84
    void  AsdMem_Zero(void* ptr, u32 size);                                 // 0x002C4B30

    // AsdProcess task factories beyond the shared declarations in
    // engine/asd_symbols.h (0x002C5978 / 0x002C4C00).
    void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag); // 0x002C34A4
    void  AsdWork_Zero(void* ptr, u32 size);                                // 0x002C3B48

    // nn::os thread/heap helpers -- same spellings as src/engine/asd_file.cpp.
    void  AsdHeap_Init(void* heap, void* buffer, u32 size);                 // 0x002BCF34
    s32   AsdThread_Create(void* out, const void* desc, void (*entry)(void*),
                           void* context, u32 stack_size, u32 priority,
                           s32 processor);                                  // 0x002BCE50
    void  AsdKernel_AbortOnFailure(s32 result);                             // 0x002C5468

    // Script/resource loading
    void  ScriptVm_LoadTable(const char* name, void* out, u32 value);       // 0x00297704

    // AsdText (c:\SMT4\XRD686\AsdSDK\Source\Gfx\Text\AsdText.cpp)
    void* AsdText_CreateDefault(u32 arg0);                                  // 0x002BDA1C
    void  AsdText_SetAlpha(void* text_handle, u32 alpha);                   // 0x002BDA10
    void  AsdText_SetColorAndScale(void* text_handle, u32 a1, u32 rgba,
                                   f32 scale);                              // 0x002BDA00

    void  Sound_PlaySE(s32 se_id);                                          // 0x002B8B78

    // CampCec shared accessors (CampCec.cpp / CampCecDraw.cpp)
    void* CampCec_GetPanelBase();                                           // 0x0024ABFC
    void* CampCec_GetMenuRoot();                                            // 0x0025487C
    void* CampCec_GetFieldMenu();                                           // 0x002B66EC
    void  CampCecFieldMenu_Init(void* menu, void* source);                  // 0x0026F084
    void  CampCecFieldMenu_Reset(void* menu);                               // 0x0026F018

    void* CampCecDraw_CreateTextBlock();                                    // 0x00309DB8
    void* CampCecDraw_CreateListBlock();                                    // 0x0031B9AC
    void  CampCecDraw_SetTextRow(void* block, const CecMessageRow* row);    // 0x0026F174
    void  CampCecDraw_SetEntryText(void* block, const CecMessageRow* row,
                                   u32 msg);                                // 0x0026F474
    int   CampCecDraw_CreateSprite(void* block);                            // 0x0026F9F4
    void  CampCecDraw_FinishSprite(void* block, u32 mode);                  // 0x0026FA70
    void  CampCecRow_ApplyTemplate(CecMessageRow* row, void* scratch);      // 0x0030A818
    CecMessageRow* CampCecMessage_GetRow(u32 index);                        // 0x0026F25C

    // CEC save-block accessors
    void* CampCec_GetSaveHeader();                                          // 0x002A8A08
    u8*   CampCec_GetSaveEntry(u32 index);                                  // 0x002A89E4
    u32   CampCec_EntryTestFlag(const u8* entry, u32 bit);                  // 0x0029EE4C

    // CampCec boot helpers
    u32   CampCec_IsModeOne();                                              // 0x0035A238
    u32   CampCec_IsModeZero();                                             // 0x0035A1A0
    void  CampCec_SetupInput(u32 enable);                                   // 0x00257BF0
    void  Status_InitEnvironment(void* env);                                // 0x002D72C4
    void  UiInput_SetMode(u32 mode);                                        // 0x0026B7EC
    void  UiInput_SetModeB(u32 mode);                                       // 0x002594CC
    void  CampCec_ThreadEntry(void* arg);                                   // 0x001EC5F4
}

// ---------------------------------------------------------------------------
// CampCecEdit.cpp (0x002D678C), 1,356 B
// ---------------------------------------------------------------------------


[[maybe_unused]] static void CampCecEdit_func_002d678c_Decompiled(void* arg) {
    CecEditWork* work = g_CecEditWork;
    if (work == nullptr) {
        // 0x002D67AC..0x002D67D0: AsdMem_Alloc(0x100,0x100,0,0x160,1).
        work = static_cast<CecEditWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(CecEditWork), 1));
        g_CecEditWork = work;
    }
    AsdMem_Zero(work, sizeof(CecEditWork));                 // 0x002D67DC

    // 0x002D67E0..0x002D6808: calc task, callback 0x001C0DFC.
    work->calc_task = AsdTask_CreateCalc("CampCecEdit Calc", 1, 0, 0,
                                         CampCecEdit_Calc, 0, 0);
    void* parent = work->calc_task;

    // 0x002D6810..0x002D68C0: five draw tasks.  The constructors return the
    // new task, but the listing never stores it: the results stay in r0 and
    // are overwritten by the next factory call.
    AsdTask_CreateDraw("CampCecEdit DrawUpLeft_b", 0x65, 0, 0,
                       CampCecEdit_DrawBase, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawUpRight_b", 0xCC, 0, 0,
                       CampCecEdit_DrawBase, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawUpLeft", 0x7D, 0, 0,
                       CampCecEdit_DrawUp, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawUpRight", 0xDB, 0, 0,
                       CampCecEdit_DrawUp, 0, 0, parent);
    AsdTask_CreateDraw("CampCecEdit DrawDown", 0xE6, 0, 0,
                       CampCecEdit_DrawDown, 0, 0, parent);

    // 0x002D68C4..0x002D6920: `mvn r0,#0` seeds every "-1" slot; the pairs
    // are written with `stm r1,{r0,r8}` (r8 = 0) at +0x100/+0x108.
    work->field_100 = -1;
    work->field_104 = 0;
    work->field_108 = -1;
    work->field_10c = 0;
    work->field_110 = -1;
    work->field_114 = -1;
    work->field_118 = 0;
    work->flag_128 = 1;                                     // `strb r6` (r6 = 1)
    work->arg_129 = static_cast<u8>(reinterpret_cast<std::uintptr_t>(arg));
    work->field_12a = 0;                                    // `strb r8`
    work->field_12c = 0;
    work->field_134 = 0;
    work->field_138 = 0x10;                                 // `stm r3,{r1,r8}`
    work->field_13c = 0;
    work->flag_141 = 0;
    work->field_144 = -0x38;                                // `mvn r2,#0x37`
    work->field_148 = 0;
    work->field_150 = 0;
    work->field_154 = 0;
    work->field_158 = 0;
    work->field_15c = -1;

    // 0x002D6924..0x002D697C: state-handler table at +0xB4.  +0xB4 is filled
    // first, then +0xB8.. and finally +0xC0..+0xD4 (the compiler scheduled
    // the stores); the values are the literal-pool words 0x002D6C40..0x002D6C60.
    work->handlers[0] = 0x002E16D0;
    work->handlers[2] = 0x002D6CD8;
    work->handlers[1] = 0x00220C5C;
    work->handlers[3] = 0x002FC864;
    work->handlers[4] = 0x002FC728;
    work->handlers[5] = 0x002EC4BC;
    work->handlers[7] = 0x00321CE0;
    work->handlers[8] = 0x00220C3C;
    work->handlers[6] = 0x00317428;

    // 0x002D6984..0x002D69A8: small integer table (+0xD8..+0xFC).  Entry 3
    // and entry 9 are swapped (3 -> 9, 9 -> 3).
    work->field_d8 = 0;
    work->field_dc = 1;
    work->field_e0 = 2;
    work->field_e4 = 9;
    work->field_e8 = 4;
    work->field_ec = 5;
    work->field_f0 = 6;
    work->field_f4 = 7;
    work->field_f8 = 8;
    work->field_fc = 3;

    // 0x002D69AC..0x002D69F0: two camp accessors, the two draw objects and
    // their initial row bindings.  `+0xAC` is still zero here because its
    // script table is loaded later (0x002D6A14).
    work->panel_base = CampCec_GetPanelBase();              // 0x0024ABFC
    work->menu_root = CampCec_GetMenuRoot();                // 0x0025487C
    work->text_block = CampCecDraw_CreateTextBlock();       // 0x00309DB8
    CampCecDraw_SetTextRow(work->text_block,
                           static_cast<const CecMessageRow*>(work->menu_root));
    work->list_block = CampCecDraw_CreateListBlock();       // 0x0031B9AC
    CampCecDraw_SetEntryText(work->list_block,
                             static_cast<const CecMessageRow*>(work->menu_root),
                             work->one_msg_mbm);

    // 0x002D69F4..0x002D6A1C: three table loads into +0xA4/+0xA8/+0xAC.
    ScriptVm_LoadTable("camp/CecEdit_scr.bf", &work->script_bf, 0);
    ScriptVm_LoadTable("camp/CecEdit_msg.mbm", &work->msg_mbm, 0);
    ScriptVm_LoadTable("camp/CecEdit_one_msg.mbm", &work->one_msg_mbm, 0);

    // 0x002D6A20..0x002D6A54: text object, full alpha, 0x64 grey colour and
    // a zero scale, then SE 0xB1.
    work->text_handle = AsdText_CreateDefault(0);
    AsdText_SetAlpha(work->text_handle, 0xFF);
    AsdText_SetColorAndScale(work->text_handle, 0, 0x646464FF, 0.0f);
    Sound_PlaySE(0xB1);

    // 0x002D6A60: three 0x14-byte rows at +0x3C with default row 0x14A.
    for (s32 i = 0; i < 3; ++i) {
        CecRowView& row = work->rows[i];
        AsdWork_Zero(&row, sizeof(row));
        row.field_04 = 0x14A;                               // `str r7,[r6,#0x40]`
    }

    // 0x002D6A88: two 0x14-byte rows at +0x14; no default row.
    for (s32 i = 0; i < 2; ++i) {
        CecRowView& row = work->grid[i];
        AsdWork_Zero(&row, sizeof(row));
    }

    // 0x002D6AA8..0x002D6AB4: one 0x14-byte row at +0x8C, default row 0x14A
    // (`str r7,[r4,#0x90]`).
    AsdWork_Zero(&work->single, sizeof(work->single));
    work->single.field_04 = 0x14A;

    // 0x002D6ABC..0x002D6AF8: bind the field menu widget returned by
    // 0x002B66EC to the CampCec panel base, reset it, then fetch the CEC
    // save header.
    void* field_menu = CampCec_GetFieldMenu();
    CampCecFieldMenu_Init(CampCec_GetPanelBase(), field_menu);
    CampCecFieldMenu_Reset(CampCec_GetPanelBase());
    const u8* save_header = static_cast<const u8*>(CampCec_GetSaveHeader());

    // 0x002D6B00..0x002D6CD0: count the available CEC entries.  The signed
    // byte array lives at save_header + 0x90F0 (`add r6,r0,#0x9000` plus
    // `ldrsb r0,[r6,#0xf0]`, 0x002D6B0C/0x002D6B10).  An entry counts when
    // source byte >= 0 and neither flag bit 0xA nor bit 1 is set; the flags
    // are read from the halfword at entry + 0x44 (0x0029EE4C).
    work->available_count = 0;
    for (s32 i = 0; i < 0x18; ++i) {
        const s8 source = reinterpret_cast<const s8*>(save_header)[0x90F0 + i];
        if (source < 0) {
            continue;
        }

        const u8* entry = CampCec_GetSaveEntry(static_cast<u32>(source));
        if (CampCec_EntryTestFlag(entry, 0xA) != 0) {
            continue;
        }
        if (CampCec_EntryTestFlag(entry, 1) != 0) {
            continue;
        }
        ++work->available_count;                            // 0x002D6CC0
    }
}

// Exact ARMv6K instruction/literal words for 0x002d678c; readable draft above remains unverified.
// DECOMP_FUNC(0x002d678c, 1356)
extern "C" u32 __h18_lift_002d678c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecEdit_func_002d678c");
extern "C" u32 __h18_lift_002d678c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    sp = (sp) - (0x10u);
    r4 = 0x43dad0u;
    r6 = 0x1u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d67d4; }
    r1 = 0xc8u;
    r0 = (0x2d67b8u) + (0x3a8u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x160u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
L_002d67d4:;
    r4 = r0;
    r1 = 0x160u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x1c0dfcu;
    r8 = 0x0u;
    r3 = r8;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = r8;
    r1 = 0x1u;
    r0 = (0x2d6800u) + (0x3a0u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r7 = 0x1ebcccu;
    _cfg_wr32(r4, r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x65u;
    r0 = (0x2d6828u) + (0x390u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xccu;
    r0 = (0x2d684cu) + (0x388u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r7 = 0x1c0d9cu;
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x7du;
    r0 = (0x2d6874u) + (0x380u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xdbu;
    r0 = (0x2d6898u) + (0x374u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = 0x210d3cu;
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xe6u;
    r0 = (0x2d68c0u) + (0x368u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r1 = (r4) + (0x108u);
    _cfg_wr32((r4 + 0x110u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (r4) + (0x100u);
    _cfg_wr32((r4 + 0x114u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = (r4) + (0x138u);
    _cfg_wr8((r4 + 0x128u), r6);
    _cfg_wr32((r4 + 0x118u), r8);
    _cfg_wr8((r4 + 0x129u), r5);
    _cfg_wr8((r4 + 0x12au), r8);
    _cfg_wr32((r4 + 0x12cu), r8);
    r1 = 0x10u;
    _cfg_wr32((r4 + 0x134u), r8);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = (r4) + (0x144u);
    r2 = (~(0x37u));
    _cfg_wr8((r4 + 0x141u), r8);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x150u), r8);
    _cfg_wr32((r4 + 0x154u), r8);
    _cfg_wr32((r4 + 0x15cu), r0);
    r0 = 0x2e16d0u;
    r7 = (r4) + (0xf0u);
    r5 = 0x7u;
    _cfg_wr32((r4 + 0xb4u), r0);
    r0 = 0x2d6cd8u;
    r2 = 0x9u;
    r3 = 0x4u;
    _cfg_wr32((r4 + 0xbcu), r0);
    r0 = 0x220c5cu;
    r12 = 0x5u;
    _cfg_wr32((r4 + 0xb8u), r0);
    r0 = 0x2fc864u;
    _cfg_wr32((r4 + 0xc0u), r0);
    r0 = 0x2fc728u;
    _cfg_wr32((r4 + 0xc4u), r0);
    r0 = 0x2ec4bcu;
    _cfg_wr32((r4 + 0xc8u), r0);
    r0 = 0x220c3cu;
    _cfg_wr32((r4 + 0xd4u), r0);
    r0 = 0x317428u;
    _cfg_wr32((r4 + 0xccu), r0);
    r0 = 0x321ce0u;
    _cfg_wr32((r4 + 0xd0u), r0);
    _cfg_wr32((r4 + 0x158u), r8);
    _cfg_wr32((r4 + 0xdcu), r6);
    _cfg_wr32((r4 + 0xe0u), r1);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0xfcu), r1);
    r0 = 0x6u;
    r6 = 0x8u;
    _cfg_wr32((r4 + 0xd8u), r8);
    r1 = (r4) + (0xe4u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_0024abfc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    /* nop/hint */
    r0 = __h18_call_00309db8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_0026f174(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031b9ac(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r0 = __h18_call_0026f474(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0xa4u);
    r0 = (0x2d6a00u) + (0x264u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0xa8u);
    r0 = (0x2d6a10u) + (0x268u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0xacu);
    r0 = (0x2d6a20u) + (0x270u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    r1 = 0xffu;
    _cfg_wr32((r4 + 0xb0u), r0);
    r0 = __h18_call_002bda10(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xb0u));
    r2 = 0x646464ffu;
    s[0] = 0x0u;
    r1 = 0x0u;
    r0 = __h18_call_002bda00(r0, r1, r2, r3);
    r0 = 0xb1u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r7 = 0x14au;
    r5 = 0x0u;
L_002d6a60:;
    r1 = 0x14u;
    r0 = (r5) + ((r5 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x3cu);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    _cfg_wr32((r6 + 0x40u), r7);
    if (N != V) { goto L_002d6a60; }
    r5 = 0x0u;
L_002d6a88:;
    r1 = 0x14u;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002d6a88; }
    r1 = 0x14u;
    r0 = (r4) + (0x8cu);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x90u), r7);
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_0024abfc(r0, r1, r2, r3);
    r1 = r5;
    /* nop/hint */
    r0 = __h18_call_0026f084(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0024abfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026f018(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x11cu), r8);
L_002d6b08:;
    r0 = (r7) + (r5);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002d6cc4; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0xau;
    /* nop/hint */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d6cc4; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d6cc4; }
    goto L_002d6cb8;
L_002d6cb8:;
    r0 = _cfg_rd32((r4 + 0x11cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x11cu), r0);
L_002d6cc4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002d6b08; }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// ---------------------------------------------------------------------------
// CampCec.cpp (0x001FFAF4), 1,068 B
// ---------------------------------------------------------------------------


[[maybe_unused]] static void CampCec_func_001ffaf4_Decompiled(void* arg) {
    (void)arg;
    CecWork* work = g_CecWork;
    if (work == nullptr) {
        // 0x001FFB04/0x001FFB24: size 0xD7C; 0x001FFB30..0x001FFB38 store it.
        work = static_cast<CecWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(CecWork), 1));
        g_CecWork = work;
    }
    AsdMem_Zero(work, sizeof(CecWork));                     // 0x001FFB44

    // 0x001FFB48..0x001FFBAC: calc task plus two draw tasks.
    work->calc_task = AsdTask_CreateCalc("CampCec Calc", 1, 0, 0,
                                         CampCec_Calc, 0, 0);
    AsdTask_CreateDraw("CampCec DrawUpLeft", 0x7D, 0, 0, CampCec_DrawUp, 0, 0,
                       work->calc_task);
    AsdTask_CreateDraw("CampCec DrawUpRight", 0xDB, 0, 0, CampCec_DrawUp, 0, 0,
                       work->calc_task);

    // 0x001FFBB8..0x001FFBD0: the first pair is at work + 0xC00 + 0x124 =
    // +0xD24 (not +0xC24); the second pair is at +0xD30, with the lone -1 at
    // +0xD2C (`stm r2,{r1,r6}`, r1 = -1, r6 = 0).
    work->field_d24 = -1;
    work->state_d28 = 0;
    work->field_d2c = -1;
    work->field_d30 = -1;
    work->field_d34 = 0;

    // 0x001FFBD4..0x001FFC44: state-handler table.  +0x30 and +0x34 share
    // the same target (0x001EBD24); +0x40 is not written by this function.
    work->handlers[0] = 0x002112C4;
    work->handlers[1] = 0x002EC530;
    work->handlers[2] = 0x002CCACC;
    work->handlers[3] = 0x001EBDF0;
    work->handlers[4] = 0x001DBE2C;
    work->handlers[5] = 0x00210FB0;
    work->handlers[6] = 0x002E1824;
    work->handlers[7] = 0x001DBDB0;
    work->handlers[8] = 0x001DC500;
    work->handlers[9] = 0x00211400;
    work->handlers[10] = 0x001EBD24;
    work->handlers[11] = 0x001EBD24;
    work->handlers[12] = 0x00310658;
    work->handlers[13] = 0x002ECE08;
    work->field_44 = 0x00220EAC;

    // 0x001FFC48..0x001FFC68: boot mode selection.  0x0035A238 -> 1;
    // otherwise 0x0035A1A0 returning 0 selects 2, non-zero stays 0.
    work->mode = 0;
    if (CampCec_IsModeOne() != 0) {
        work->mode = 1;
    } else if (CampCec_IsModeZero() == 0) {
        work->mode = 2;
    }

    // 0x001FFC70/0x001FFC74: clear the "mode 0 started" byte before the
    // branch so both paths observe it.
    work->flag_d64 = 0;
    if (work->mode != 0) {
        // 0x001FFC7C..0x001FFCAC: script/message tables and state 0x0D.
        ScriptVm_LoadTable("camp/CecMain_scr.bf", &work->script_bf, 0);
        ScriptVm_LoadTable("camp/CecMain_msg.mbm", &work->msg_mbm, 0);
        work->state_d28 = 0x0D;
        return;
    }

    // 0x001FFCB4..0x001FFD34: interactive CEC boot path.
    Sound_PlaySE(0x03);
    work->flag_d61 = 0;
    work->flag_d62 = 1;
    work->flag_d63 = 0;
    Sound_PlaySE(0xB9);
    CampCec_SetupInput(0);                                  // 0x00257BF0
    Status_InitEnvironment(reinterpret_cast<u8*>(g_CecWork) + 0xA0); // 0x002D72C4
    Sound_SetSequenceState(0);                              // 0x001A7F30
    Sound_RequestBgm(0x01000062, 0, 0x3C);            // 0x002A0640
    ui::RunWin_Init();                                      // 0x002027DC
    RunWin_OpenDefault();                                 // 0x0032FEF4
    UiInput_SetMode(2);                                     // 0x0026B7EC
    UiInput_SetModeB(2);                                    // 0x002594CC
    work->flag_d65 = 0;
    work->field_d68 = 0;

    // 0x001FFD38..0x001FFD64: a 0x1000-byte work buffer
    // (AsdWork_Alloc(0x100,0x100,0,0x1000,0x1000,1)).
    work->thread_buffer = AsdWork_Alloc(0x100, 0x100, 0, 0x1000, 0x1000, 1);

    // 0x001FFD68..0x001FFDA8: 0x18-byte heap block, cleared by hand, then
    // AsdHeap_Init(heap, thread_buffer, 0x1000).
    work->heap = engine::AsdMemory_func_002c23f8(0x18);
    if (work->heap != nullptr) {
        auto* words = static_cast<u32*>(work->heap);
        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
        static_cast<u8*>(work->heap)[0x10] = 0;             // `strb r6,[r0,#0x10]`
    }
    AsdHeap_Init(work->heap, work->thread_buffer, 0x1000);

    // 0x001FFDAC..0x001FFE24: spawn the CEC worker thread.  The descriptor is
    // the four-word block at sp+0x10; the stack size is heap[+0x08] plus
    // heap[+0x0C]; priority 0x11, processor -1.  As in src/nn/mobiclip.cpp the
    // context argument is the address of a local holding the work pointer.
    struct ThreadDesc {
        u32 a;
        u32 b;
        u32 c;
        u32 d;
    } desc = {
        4,
        static_cast<u32>(0x003F70E0),
        static_cast<u32>(0x003F721C),
        static_cast<u32>(0x003F71A0),
    };

    const u32* heap_words = static_cast<const u32*>(work->heap);
    const u32 stack_size = heap_words[2] + heap_words[3];   // +0x08 + +0x0C
    void* thread_arg = work;

    const s32 result = AsdThread_Create(&work->thread_result, &desc,
                                        CampCec_ThreadEntry, &thread_arg,
                                        stack_size, 0x11, -1);
    if ((result & 0x7E00000) != 0x600000 && result < 0) {
        AsdKernel_AbortOnFailure(result);                   // 0x001FFE18
    }
}

// Exact ARMv6K instruction/literal words for 0x001ffaf4; readable draft above remains unverified.
// DECOMP_FUNC(0x001ffaf4, 1068)
extern "C" u32 __h18_lift_001ffaf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCec_func_001ffaf4");
extern "C" u32 __h18_lift_001ffaf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r7 = 0x1u;
    r8 = 0x43daa8u;
    r5 = 0xd7cu;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ffb3c; }
    r1 = (r7) + (0x118u);
    r0 = (0x1ffb20u) + (0x30cu);
    r0 = r0;
    r1 = 0x100u;
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r8, r0);
L_001ffb3c:;
    r4 = r0;
    r1 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x18b10cu;
    r6 = 0x0u;
    r3 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = r6;
    r1 = 0x1u;
    r0 = (0x1ffb68u) + (0x300u);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r5 = 0x18af6cu;
    _cfg_wr32(r4, r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x7du;
    r0 = (0x1ffb90u) + (0x2ecu);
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
    r1 = 0xdbu;
    r0 = (0x1ffbb4u) + (0x2dcu);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r2 = (r4) + (0xc00u);
    r2 = (r2) + (0x124u);
    r1 = (~(0x0u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (r4) + (0xd30u);
    _cfg_wr32((r4 + 0xd2cu), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = 0x2112c4u;
    r0 = 0x1ebd24u;
    _cfg_wr32((r4 + 0x8u), r1);
    r1 = 0x2ec530u;
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = 0x2ccaccu;
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = 0x1ebdf0u;
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = 0x1dbe2cu;
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = 0x210fb0u;
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = 0x2e1824u;
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = 0x211400u;
    _cfg_wr32((r4 + 0x2cu), r1);
    r1 = 0x1dbdb0u;
    _cfg_wr32((r4 + 0x24u), r1);
    r1 = 0x1dc500u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x28u), r1);
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = 0x310658u;
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = 0x2ece08u;
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = 0x220eacu;
    _cfg_wr32((r4 + 0x44u), r0);
    _cfg_wr32((r4 + 0xd5cu), r6);
    r0 = __h18_call_0035a238(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xd5cu), r7); }
    if (!Z) { goto L_001ffc6c; }
    r0 = __h18_call_0035a1a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr32((r4 + 0xd5cu), r0); }
L_001ffc6c:;
    r0 = _cfg_rd32((r4 + 0xd5cu));
    _cfg_wr8((r4 + 0xd64u), r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ffcb4; }
    r1 = (r4) + (0xc00u);
    r2 = 0x0u;
    r1 = (r1) + (0xf4u);
    r0 = (0x1ffc90u) + (0x24cu);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r1 = (r4) + (0xc00u);
    r2 = 0x0u;
    r1 = (r1) + (0xf8u);
    r0 = (0x1ffca4u) + (0x24cu);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0xdu;
    _cfg_wr32((r4 + 0xd28u), r0);
L_001ffcac:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001ffcb4:;
    r0 = 0x3u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xd61u), r6);
    _cfg_wr8((r4 + 0xd62u), r7);
    r0 = 0xb9u;
    _cfg_wr8((r4 + 0xd63u), r6);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0xa0u);
    r0 = __h18_call_002d72c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_001a7f30(r0, r1, r2, r3);
    r0 = 0x1000062u;
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002027dc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0032fef4(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop */
    r0 = __h18_call_0026b7ec(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop */
    r0 = __h18_call_002594cc(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xd65u), r6);
    r1 = 0x23du;
    r0 = (0x1ffd44u) + (0xe8u);
    _cfg_wr32((r4 + 0xd68u), r6);
    r0 = r0;
    r0 = 0x1000u;
    r3 = r0;
    r1 = 0x100u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd78u), r0);
    r1 = r5;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001ffd94; }
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    _cfg_wr8((r0 + 0x10u), r6);
L_001ffd94:;
    r5 = (r4) + (0xc00u);
    _cfg_wr32((r4 + 0xd6cu), r0);
    r1 = _cfg_rd32((r4 + 0xd78u));
    r5 = (r5) + (0x16cu);
    r2 = 0x1000u;
    r0 = __h18_call_002bcf34(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r4);
    r0 = (r4) + (0xd70u);
    r1 = _cfg_rd32(r5);
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x3f70e0u;
    r5 = (sp) + (0x8u);
    r3 = (~(0x1u));
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x3f721cu;
    r12 = 0x11u;
    r2 = 0x1ec5f4u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x3f71a0u;
    _cfg_wr32((sp + 0x1cu), r4);
    r4 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = (sp) + (0x20u);
    r1 = (r1) + (r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r1, 0x600000u, N, Z, C, V);
    if (!Z) { r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z); }
    if (Z) { goto L_001ffcac; }
    r0 = __h18_call_002c5468(r0, r1, r2, r3);
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// ---------------------------------------------------------------------------
// CampCecView.cpp (0x002D7410), 1,012 B
// ---------------------------------------------------------------------------


[[maybe_unused]] static void CampCecView_func_002d7410_Decompiled(void* arg) {
    (void)arg;
    CecViewWork* work = g_CecViewWork;
    if (work == nullptr) {
        // 0x002D7428..0x002D7450: AsdMem_Alloc(0x100,0x100,0,0x16C,1).
        work = static_cast<CecViewWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(CecViewWork), 1));
        g_CecViewWork = work;
    }
    AsdMem_Zero(work, sizeof(CecViewWork));                 // 0x002D745C

    // 0x002D7460..0x002D7550: calc task and five draw tasks.
    work->calc_task = AsdTask_CreateCalc("CampCecView Calc", 1, 0, 0,
                                         CampCecView_Calc, 0, 0);
    AsdTask_CreateDraw("CampCecView DrawUpLeft_b", 0x65, 0, 0,
                       CampCecView_DrawBase, 0, 0, work->calc_task);
    AsdTask_CreateDraw("CampCecView DrawUpRight_b", 0xCC, 0, 0,
                       CampCecView_DrawBase, 0, 0, work->calc_task);
    AsdTask_CreateDraw("CampCecView DrawUpLeft", 0x81, 0, 0,
                       CampCecView_DrawUp, 0, 0, work->calc_task);
    AsdTask_CreateDraw("CampCecView DrawUpRight", 0xDF, 0, 0,
                       CampCecView_DrawUp, 0, 0, work->calc_task);
    AsdTask_CreateDraw("CampCecView DrawDown", 0xE6, 0, 0,
                       CampCecView_DrawDown, 0, 0, work->calc_task);

    // 0x002D7554..0x002D7570: cleared counters/flags.
    work->field_13c = 0;
    work->field_140 = 0;
    work->field_144 = 0;
    work->visible_count = 0;
    work->field_150 = 0;
    work->flag_164 = 0;
    work->flag_165 = 0;
    work->field_168 = 0;

    // 0x002D7574..0x002D759C: walk the twelve CEC message rows and count the
    // ones whose +0x48 halfword is non-zero (0x0026F25C clamps index >= 0xC
    // to a null row).
    for (s32 i = 0; i < 0xC; ++i) {
        const CecMessageRow* row = CampCecMessage_GetRow(static_cast<u32>(i));
        if (row->field_48 != 0) {
            ++work->visible_count;
        }
    }

    // 0x002D75A0..0x002D75CC: message table and the two camp accessors.
    ScriptVm_LoadTable("camp/CecEdit_one_msg.mbm", &work->one_msg_mbm, 0);
    work->panel_base = CampCec_GetPanelBase();              // 0x0024ABFC
    work->current_row = CampCecMessage_GetRow(static_cast<u32>(work->field_13c));

    // 0x002D75D0..0x002D75E8: three text blocks at +0x12C.
    for (s32 i = 0; i < 3; ++i) {
        work->text_blocks[i] = CampCecDraw_CreateTextBlock(); // 0x00309DB8
    }
    work->list_block = CampCecDraw_CreateListBlock();       // 0x0031B9AC

    // 0x002D75F4..0x002D762C: bind rows [field_140 + i] to text block i when
    // the row's +0x48 halfword is set.
    for (s32 i = 0; i < 3; ++i) {
        const CecMessageRow* row =
            CampCecMessage_GetRow(work->field_140 + static_cast<u32>(i));
        if (row->field_48 != 0) {
            CampCecDraw_SetTextRow(work->text_blocks[i], row);
        }
    }

    // 0x002D7630..0x002D764C: refresh the current row and bind the list block
    // to it plus the one-message table.
    work->current_row = CampCecMessage_GetRow(static_cast<u32>(work->field_13c));
    CampCecDraw_SetEntryText(work->list_block,
                             static_cast<const CecMessageRow*>(work->current_row),
                             work->one_msg_mbm);

    // 0x002D7650..0x002D769C: clear the current row's display ranges and, if
    // the panel base owns a live widget, install the zeroed template, reset
    // the widget and remember the current row.
    u8 row_template[0x8C];
    CampCecRow_ApplyTemplate(
        static_cast<CecMessageRow*>(work->current_row), row_template);
    if (CampCecDraw_CreateSprite(work->panel_base) != 0) {
        CampCecFieldMenu_Init(work->panel_base, row_template);
        CampCecFieldMenu_Reset(work->panel_base);
        CampCecDraw_FinishSprite(work->panel_base, 0);
        work->field_14c = static_cast<u32>(work->field_13c);
    }

    // 0x002D76A0..0x002D76EC: two clear rows at +0xA0 and five at +0xC8;
    // every +0xC8 row receives default row 0x14A at record +0x04.
    for (s32 i = 0; i < 2; ++i) {
        AsdWork_Zero(&work->grid_a[i], sizeof(CecRowView));
    }
    for (s32 i = 0; i < 5; ++i) {
        CecRowView& row = work->grid_b[i];
        AsdWork_Zero(&row, sizeof(row));
        row.field_04 = 0x14A;                               // `str r7,[r6,#0xcc]`
    }

    // 0x002D76F0..0x002D76FC: epilogue tail-calls SE 0xB2.
    Sound_PlaySE(0xB2);
}

// Exact ARMv6K instruction/literal words for 0x002d7410; readable draft above remains unverified.
// DECOMP_FUNC(0x002d7410, 1012)
extern "C" u32 __h18_lift_002d7410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecView_func_002d7410");
extern "C" u32 __h18_lift_002d7410(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8cu);
    r7 = 0x43db10u;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d7454; }
    r1 = 0x74u;
    r0 = (0x2d7434u) + (0x2d0u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x16cu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r7, r0);
L_002d7454:;
    r4 = r0;
    r1 = 0x16cu;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x1c0f14u;
    r5 = 0x0u;
    r3 = r5;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r5;
    r1 = 0x1u;
    r0 = (0x2d7480u) + (0x2c4u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r6 = 0x1ec8c0u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x65u;
    r0 = (0x2d74a4u) + (0x2b8u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xccu;
    r0 = (0x2d74ccu) + (0x2acu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r6 = 0x1c0eb0u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x81u;
    r0 = (0x2d74f8u) + (0x2a0u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xdfu;
    r0 = (0x2d7520u) + (0x290u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = 0x211484u;
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0xe6u;
    r0 = (0x2d7550u) + (0x27cu);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x13cu), r5);
    _cfg_wr32((r4 + 0x140u), r5);
    _cfg_wr32((r4 + 0x144u), r5);
    _cfg_wr32((r4 + 0x148u), r5);
    _cfg_wr32((r4 + 0x150u), r5);
    _cfg_wr8((r4 + 0x164u), r5);
    _cfg_wr8((r4 + 0x165u), r5);
    _cfg_wr32((r4 + 0x168u), r5);
L_002d7574:;
    r0 = r5;
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d7594; }
    r0 = _cfg_rd32((r4 + 0x148u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x148u), r0);
L_002d7594:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002d7574; }
    r2 = 0x0u;
    r1 = (r4) + (0x160u);
    r0 = (0x2d75b0u) + (0x234u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0024abfc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x13cu));
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
L_002d75d0:;
    /* nop */
    r0 = __h18_call_00309db8(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 2u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    _cfg_wr32((r1 + 0x12cu), r0);
    if (N != V) { goto L_002d75d0; }
    r0 = __h18_call_0031b9ac(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x138u), r0);
    r6 = _cfg_rd32(r7);
    r5 = 0x0u;
L_002d75fc:;
    r0 = _cfg_rd32((r6 + 0x140u));
    r0 = (r0) + (r5);
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d7624; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x12cu));
    r0 = __h18_call_0026f174(r0, r1, r2, r3);
L_002d7624:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_002d75fc; }
    r0 = _cfg_rd32((r6 + 0x13cu));
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0xcu), r0);
    r5 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r5 + 0x138u));
    r1 = _cfg_rd32((r5 + 0xcu));
    r2 = _cfg_rd32((r5 + 0x160u));
    r0 = __h18_call_0026f474(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = sp;
    r0 = __h18_call_0030a818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    /* nop */
    r0 = __h18_call_0026f9f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002d76a0; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = sp;
    r0 = __h18_call_0026f084(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    /* nop */
    r0 = __h18_call_0026f018(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x13cu));
    _cfg_wr32((r5 + 0x14cu), r0);
L_002d76a0:;
    r5 = 0x0u;
L_002d76a4:;
    r1 = 0x14u;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xa0u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002d76a4; }
    r7 = 0x14au;
    r5 = 0x0u;
L_002d76cc:;
    r1 = 0x14u;
    r0 = (r5) + ((r5 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0xc8u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    _cfg_wr32((r6 + 0xccu), r7);
    if (N != V) { goto L_002d76cc; }
    sp = (sp) + (0x8cu);
    r0 = 0xb2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x002f5bc0, 512)


// ---------------------------------------------------------------------------
// CampCecSetting.cpp (0x002F5BC0), 512 B
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_002f5bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecSetting_func_002f5bc0");
extern "C" u32 __h18_lift_002f5bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x14u);
    r6 = 0x1u;
    r4 = 0x43daf8u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002f5c04; }
    r1 = 0x61u;
    r0 = (0x2f5be8u) + (0x114u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x44u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
L_002f5c04:;
    r4 = r0;
    r1 = 0x44u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x1fff64u;
    r5 = 0x0u;
    r3 = r5;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r5;
    r1 = 0x1u;
    r0 = (0x2f5c30u) + (0x110u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r7 = 0x1fff48u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x81u;
    r0 = (0x2f5c54u) + (0x104u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xdfu;
    r0 = (0x2f5c7cu) + (0xf8u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0x8u);
    r0 = (0x2f5c98u) + (0xf8u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0xcu);
    r0 = (0x2f5ca8u) + (0x100u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x2u;
    lr = (r4) + (0x18u);
    _cfg_wr32((r4 + 0x38u), r5);
    r1 = 0x3u;
    r2 = 0x4u;
    r3 = 0x5u;
    r12 = 0x6u;
    _cfg_wr8((r4 + 0x3cu), r0);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r1 = (r4) + (0x10u);
    r4 = (r4) + (0x2cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = 0xau;
    r8 = 0x7u;
    r9 = 0xbu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    sp = (sp) + (0x14u);
    r0 = 0xe2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
    return r0;
}

} // namespace smt4::camp
