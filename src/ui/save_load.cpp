#include "ui/save_load.h"
#include "ui/window.h"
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


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001a1954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a1954"); // 0x001a1954
extern "C" u32 __h18_call_001a6c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a6c38"); // 0x001a6c38
extern "C" u32 __h18_call_001b0ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001b0ae8"); // 0x001b0ae8
extern "C" u32 __h18_call_001ddb1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_IsState8"); // 0x001ddb1c
extern "C" u32 __h18_call_001ff830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ff830"); // 0x001ff830
extern "C" u32 __h18_call_00202e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00202e38"); // 0x00202e38
extern "C" u32 __h18_call_002122e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002122e0"); // 0x002122e0
extern "C" u32 __h18_call_00224ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocBootProcess_func_00224ae0"); // 0x00224ae0
extern "C" u32 __h18_call_0026b734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b734"); // 0x0026b734
extern "C" u32 __h18_call_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7cc"); // 0x0026b7cc
extern "C" u32 __h18_call_0026b7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7ec"); // 0x0026b7ec
extern "C" u32 __h18_call_0026b810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_SetMode1EB9"); // 0x0026b810
extern "C" u32 __h18_call_0026b830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b830"); // 0x0026b830
extern "C" u32 __h18_call_0026b844(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b844"); // 0x0026b844
extern "C" u32 __h18_call_0026b854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b854"); // 0x0026b854
extern "C" u32 __h18_call_0026b864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b864"); // 0x0026b864
extern "C" u32 __h18_call_0026b874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SaveLoadProcess_Init"); // 0x0026b874
extern "C" u32 __h18_call_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026f0d8"); // 0x0026f0d8
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init"); // 0x0028c2a8
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002972e8"); // 0x002972e8
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_002998d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002998d8"); // 0x002998d8
extern "C" u32 __h18_call_00299974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00299974"); // 0x00299974
extern "C" u32 __h18_call_0029a25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029a25c"); // 0x0029a25c
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029a320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a320"); // 0x0029a320
extern "C" u32 __h18_call_0029a384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a384"); // 0x0029a384
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b85bc"); // 0x002b85bc
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5948"); // 0x002c5948
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002cecd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SearchWin_IsActive"); // 0x002cecd8
extern "C" u32 __h18_call_002d8fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d8fac"); // 0x002d8fac
extern "C" u32 __h18_call_002db990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002db990"); // 0x002db990
extern "C" u32 __h18_call_002feb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002feb94"); // 0x002feb94
extern "C" u32 __h18_call_002feba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002feba4"); // 0x002feba4
extern "C" u32 __h18_call_00322d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SaveLoadProcess_Read"); // 0x00322d70
extern "C" u32 __h18_call_00322f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SaveLoadProcess_Close"); // 0x00322f0c


namespace smt4::ui {

// Helpers referenced by saveLoadUI_Init / saveLoadUI_DrawMain.  The canonical
// UiGpu_SetViewportParams / AsdTask_CreateCalc declarations come from
// engine/asd_symbols.h; the remaining spellings match src/ui/status.cpp.
extern "C" {
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag); // 0x002C4B84
    void  AsdMem_Zero(void* ptr, u32 size);                                     // 0x002C4B30
    void  UiGpu_BeginPass(void* gpu_state);                                     // 0x002C3BA8
    void  UiSprite_DrawPanelDirect(s32 type, s32 id, s32 sub_id,
                                   s32 x, s32 y, s32 flag);                     // 0x002BF460
    void  func_00214960(void*);                                                 // 0x00214960
    u8*   ui_func_002c0ac8();                                                   // 0x002c0ac8
    void* engine_func_002c54f0(u32, u32, u32, u32, u32);                        // 0x002c54f0
    void  SaveLoad_Thread_func_00247c64(u32, u32, u32, void*, u32);             // 0x00247c64
    s32   script_vm_func_001a1bf8();                                            // 0x001a1bf8
    void* ui_func_0026b844();                                                   // 0x0026b844
    void  ui_func_002bcf58(void*, const void*, u32);                            // 0x002bcf58
    void* ui_func_0026b830();                                                   // 0x0026b830
    void  ui_func_002adb40(void*, const void*);                                 // 0x002adb40
    u8*   ui_func_002c0b94();                                                   // 0x002c0b94
    void  ui_func_0026b734();                                                   // 0x0026b734
    void  ui_func_002e0c54();                                                   // 0x002e0c54
    void  engine_func_002c5ff4(void*, const void*, u32);                        // 0x002c5ff4
    void  engine_func_002c4360(void*);                                          // 0x002c4360
    void  ui_func_0026b7ec(s32);                                                // 0x0026b7ec
    void  camp_func_002594cc(s32);                                              // 0x002594cc
    void  ui_func_002594ac(s32);                                                // 0x002594ac
    void  ui_func_001ec8e4(void*, u32, u32);                                    // 0x001ec8e4
    void  camp_func_002ef890(void*);                                            // 0x002ef890
    void  ui_func_00324d6c(void*);                                              // 0x00324d6c
    void  ui_func_00311350(void*);                                              // 0x00311350
    extern u8* g_AsdGpuState;                                                   // 0x0044EA00
}

SaveLoadUIManager g_SaveLoadUIManager = {0, {0, 0, 0}, nullptr, 0, 0}; // 0x0044DE28

// DECOMP_FUNC(0x00191eac, 208)
void saveLoadUI_Init() {
    auto* const work = static_cast<SaveLoadUIWork*>(
        AsdMem_Alloc(0x10000, 0x100, 0, sizeof(SaveLoadUIWork), 1));
    g_SaveLoadUIManager.work = work;
    work->pad_04[0] = 0;
    work->calc_task = AsdTask_CreateCalc(
        "BOOT C", 2, 0, 0, func_001c8d28, reinterpret_cast<void*>(&func_00214960), 0);
    work->state = 0x11;
    work->sub_state = 0;
}

extern "C" {
    u32  ui_func_0026b9ec(u32 record, u32 id);                                  // 0x0026b9ec
    u32  ui_func_0026b9a4(u32 id);                                              // 0x0026b9a4
}
static inline void func_002b7f0a(void* base, s32 count, s32 size, u32 comparator) {
    reinterpret_cast<void (*)(void*, s32, s32, u32)>(0x002b7f0bu)(base, count, size, comparator);
}

// DECOMP_FUNC(0x001c897c, 940)
void saveLoadUI_DrawMain(void* work_arg, u32 record_arg, void* src_arg, s32 skip_idx) {
    static constexpr u32 kComparatorAddr = 0x002C6DD8;

    auto* const work = static_cast<u8*>(work_arg);
    auto* const src = static_cast<u8*>(src_arg);
    auto* const slots = reinterpret_cast<u16*>(work + 0xD134);
    auto* const ids = reinterpret_cast<u16*>(work + 0xD114);
    auto* const flags = reinterpret_cast<u16*>(work + 0xD124);
    auto* const src_ids = reinterpret_cast<const u16*>(src + 0x34);
    auto* const count_a = reinterpret_cast<s32*>(work + 0xD2C4);
    auto* const count_b = reinterpret_cast<s32*>(work + 0xD2C8);

    for (s32 i = 0; i < 8; ++i) {
        const u16 cur_id = ids[i];
        if (cur_id == 0 || skip_idx == -1 || i == skip_idx || cur_id != src_ids[skip_idx]) {
            continue;
        }

        const u16 old_id = cur_id;
        const u16 new_id = src_ids[i];
        ids[i] = new_id;
        work[0xD2D0 + i] = 1;

        for (s32 j = 0; j < 7; ++j) {
            if (slots[j + 1] == slots[0]) {
                slots[j + 1] = 0;
                func_002b7f0a(slots, 8, 2, kComparatorAddr);
            }
        }

        const s32 count = *count_a;
        for (s32 k = count; k > 0; --k) {
            slots[k] = slots[k - 1];
        }
        for (s32 k = count; k < 8; ++k) {
            slots[k] = 0;
        }

        if (ui_func_0026b9ec(record_arg, new_id) != 0) {
            if (slots[1] == new_id) {
                slots[0] = 0;
            } else {
                slots[0] = new_id;
                for (s32 j = 0; j < 7; ++j) {
                    if (slots[j + 1] == slots[0]) {
                        slots[j + 1] = 0;
                        func_002b7f0a(slots, 8, 2, kComparatorAddr);
                    }
                }
            }
        } else {
            slots[0] = 0;
            func_002b7f0a(slots, 8, 2, kComparatorAddr);
        }

        const u32 old_flag = ui_func_0026b9a4(old_id);
        const u32 new_flag = ui_func_0026b9ec(record_arg, new_id);
        if (old_flag != 0 && new_flag == 0) {
            if (new_id != 0) {
                --(*count_b);
            }
            --(*count_a);
            flags[i] = 0;
        } else if (old_flag == 0 && new_flag != 0) {
            ++(*count_b);
            flags[i] = 1;
        } else if ((old_flag == 0 && new_flag == 0) || new_id == 0) {
            --(*count_a);
        }

        saveLoadUI_DrawMain(work, record_arg, src, i);
        return;
    }
}

// Callback entry begins with an LDR at 0x001c8d28; its prologue follows at 0x001c8d2c.
// The full span retains its state-dispatch table and trailing literal pool.
// DECOMP_FUNC(0x001c8d28, 6108)
extern "C" u32 __h18_lift_001c8d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c8d28");
extern "C" u32 __h18_lift_001c8d28(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44de28u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001c8da0; case 1u: goto L_001c8dbc; case 2u: goto L_001c93ec; case 3u: goto L_001c997c; case 4u: goto L_001c9a64; case 5u: goto L_001c9b54; case 6u: goto L_001c9d28; case 7u: goto L_001c9d7c; case 8u: goto L_001c9ec4; case 9u: goto L_001ca350; case 10u: goto L_001ca4a8; case 11u: goto L_001ca4a8; case 12u: goto L_001ca4a8; case 13u: goto L_001ca4a8; case 14u: goto L_001ca4a8; case 15u: goto L_001ca3e0; case 16u: goto L_001ca404; case 17u: goto L_001ca430; case 18u: goto L_001ca448; case 19u: goto L_001ca46c; case 20u: goto L_001ca484; case 21u: goto L_001ca4b0; default: break; } }
    goto L_001ca4a8;
L_001c8da0:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x8u), r1);
    goto L_001c8eb4;
L_001c8dbc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001c8dec; case 1u: goto L_001c8e54; case 2u: goto L_001c8ebc; case 3u: goto L_001c8ed0; case 4u: goto L_001c9194; case 5u: goto L_001c91fc; case 6u: goto L_001c9204; case 7u: goto L_001c9318; default: break; } }
    goto L_001ca4a8;
L_001c8dec:;
    /* nop/hint */
    r0 = __h18_call_0028c2a8(r0, r1, r2, r3);
    r0 = 0x9u;
    /* nop/hint */
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0026b874(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    goto L_001c8eb4;
L_001c8e54:;
    /* nop/hint */
    r0 = __h18_call_0026b864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_0026b854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8e98; }
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x80u;
    r0 = (r4) + (0x24cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_001c8ea8;
L_001c8e98:;
    r1 = 0x80u;
    r0 = (r4) + (0x24cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x0u;
L_001c8ea8:;
    _cfg_wr8((r4 + 0x34cu), r0);
L_001c8eac:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
L_001c8eb4:;
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_001ca4a8;
L_001c8ebc:;
    r0 = 0x2u;
    r0 = __h18_call_0026b874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c8eac;
L_001c8ed0:;
    /* nop/hint */
    r0 = __h18_call_0026b864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r1 = 0x0u;
    r0 = 0x36u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x240u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0x244u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001ca4a8; }
    r0 = _cfg_rd32((r4 + 0x360u));
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_0026b854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c8f4c; }
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x80u;
    r0 = (r4) + (0x2ccu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_001c8f5c;
L_001c8f4c:;
    r1 = 0x80u;
    r0 = (r4) + (0x2ccu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x0u;
L_001c8f5c:;
    _cfg_wr8((r4 + 0x34du), r0);
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x37cu));
    r2 = 0x80u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = __h18_call_0026b830(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x380u));
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x384u));
    r2 = 0x24d28u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r8 = 0x44de28u;
    r5 = 0x0u;
L_001c8f94:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (r5);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c8fd4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd32(r0);
    r1 = (r4) + ((r5 << 7u));
    r3 = (r1) + (0x200u);
    _cfg_wr32((r1 + 0x25eu), r2);
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r1 + 0x262u), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x266u), r2);
    r0 = _cfg_rd16((r0 + 0xcu));
    _cfg_wr16((r3 + 0x6au), r0);
L_001c8fd4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001c8f94; }
    r5 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r5 + 0x360u));
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    s[0] = 0x0u;
    r0 = _cfg_rd32((r5 + 0x360u));
    s[1] = 0xc61c4000u;
    s[2] = s[0];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r6 = _cfg_rd32((r5 + 0x350u));
    r2 = 0xeu;
    r0 = (r5) + ((r0 << 7u));
    r7 = (r0) + (0x24cu);
    r0 = _cfg_rd32((r0 + 0x25eu));
    r1 = (r7) + (0x30u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r7 + 0x16u));
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = _cfg_rd32((r7 + 0x1au));
    _cfg_wr32((r6 + 0x8u), r0);
    r0 = _cfg_rd16((r7 + 0x1eu));
    _cfg_wr16((r6 + 0xcu), r0);
    r0 = _cfg_rd32((r7 + 0x3eu));
    _cfg_wr32((r6 + 0xeu), r0);
    r0 = _cfg_rd32((r7 + 0x42u));
    _cfg_wr32((r6 + 0x12u), r0);
    r0 = _cfg_rd32((r7 + 0x46u));
    _cfg_wr32((r6 + 0x16u), r0);
    r0 = _cfg_rd16((r7 + 0x4au));
    _cfg_wr16((r6 + 0x1au), r0);
    r0 = (r6) + (0x1cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd16((r7 + 0x24u));
    r1 = r7;
    _cfg_wr16((r6 + 0x2au), r0);
    r0 = _cfg_rd16((r7 + 0x26u));
    _cfg_wr16((r6 + 0x2cu), r0);
    r0 = _cfg_rd32((r7 + 0x20u));
    _cfg_wr32((r6 + 0x30u), r0);
    r0 = (r6) + (0x4cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r7 + 0x4cu));
    _cfg_wr8((r6 + 0x76u), r0);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r0 = (r0) + (0x54u);
    r1 = r7;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    /* nop/hint */
    r0 = __h18_call_0029a384(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r5) + ((r0 << 7u));
    r0 = _cfg_add_f(r0, 0x24cu, N, Z, C, V);
    if (Z) { goto L_001c90d4; }
    r0 = _cfg_rd8((r0 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0026b810(r0, r1, r2, r3);
L_001c90d4:;
    { u32 _a = (r8 + 0x4u); u32 _wb = (r8 + 0x4u); r1 = _cfg_rd32(_a); r8 = _wb; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_001c9168; }
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x1u;
L_001c9110:;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = _cfg_rd16((r0 + 0x8u));
    r0 = 0x1u;
    r0 = __h18_call_0029a320(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = _cfg_rd16((r0 + 0xau));
    r0 = 0x2u;
    r0 = __h18_call_0029a320(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = _cfg_rd16((r0 + 0x6u));
    r0 = 0x0u;
    r0 = __h18_call_0029a320(r0, r1, r2, r3);
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x350u));
    r2 = 0xeu;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x355u), r0);
    goto L_001c8eac;
L_001c9168:;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    goto L_001c9110;
L_001c9194:;
    /* nop/hint */
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x44de28u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ca4a8; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca4a8;
L_001c91fc:;
    r0 = 0x6u;
    goto L_001c8eb4;
L_001c9204:;
    r6 = 0x44de28u;
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c9234; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
L_001c9234:;
    /* nop/hint */
    r0 = __h18_call_001ddb1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = (r5) + (0x1b4u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c927c; }
    r0 = 0x1u;
    s[0] = 0x3f800000u;
    _cfg_wr8((r5 + 0x70u), r0);
    _cfg_wr32((r5 + 0x1cu), s[0]);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = (r5) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x2cu), s[0]);
L_001c927c:;
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r0 = (r5) + (0x128u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = (r5) + (0x1b4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x6cu), r0);
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x128u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    { u32 _a = (r6 + 0x4u); u32 _wb = (r6 + 0x4u); r1 = _cfg_rd32(_a); r6 = _wb; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ca4a8; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca4a8;
L_001c9318:;
    r6 = 0x44de28u;
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = (r5) + (0x1b4u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9350; }
    r0 = 0x1u;
    s[0] = 0x3f800000u;
    _cfg_wr8((r5 + 0x70u), r0);
    _cfg_wr32((r5 + 0x1cu), s[0]);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = (r5) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x2cu), s[0]);
L_001c9350:;
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r0 = (r5) + (0x128u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = (r5) + (0x1b4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x6cu), r0);
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x128u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca4a8; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r5 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x354u), r5);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = 0x51u;
    r0 = 0x36u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x40u), r0);
    r1 = 0x52u;
    r0 = 0x36u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
    _cfg_wr8((r4 + 0x37au), r5);
    goto L_001ca4a8;
L_001c93ec:;
    /* nop/hint */
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9428; }
    r0 = _cfg_rd8((r4 + 0x355u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c9428; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x355u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
L_001c9428:;
    /* nop/hint */
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9564; }
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c9464; }
    r0 = 0x2u;
    r0 = __h18_call_0026f0d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9564; }
L_001c9464:;
    r0 = 0x100016eu;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r1 = 0x44de28u;
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029e260(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = 0xeu;
    r1 = (r4) + (0x364u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r5 = (r4) + (0x300u);
    r0 = 0x1u;
    r1 = _cfg_rd16((r5 + 0x6cu));
    r0 = __h18_call_002998d8(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x6eu));
    r0 = 0x2u;
    r0 = __h18_call_002998d8(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x6au));
    r0 = 0x0u;
    r0 = __h18_call_002998d8(r0, r1, r2, r3);
    r5 = 0x1u;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x355u), r5);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x71u), r5);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x9cu);
    _cfg_wr8((r4 + 0x70u), r5);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x128u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1b4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001c9564:;
    r8 = 0x44de28u;
    r5 = (r8) + (0x4u);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r6 = r5;
    r0 = _cfg_rd32((r5 + 0x40u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c95a4; }
    r0 = _cfg_rd32((r6 + 0x40u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c95bc; }
L_001c95a4:;
    r0 = _cfg_rd32((r6 + 0x44u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r8 + 0x8u), r0); }
L_001c95bc:;
    r0 = _cfg_rd32((r6 + 0x44u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c95ec; }
    r0 = _cfg_rd32((r6 + 0x44u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c9604; }
L_001c95ec:;
    r0 = _cfg_rd32((r6 + 0x40u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((r8 + 0x8u), r0); }
L_001c9604:;
    r0 = _cfg_rd32((r6 + 0x40u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c962c; }
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x5cu), r1);
    _cfg_wr32((r8 + 0x8u), r0);
L_001c962c:;
    r0 = _cfg_rd32((r6 + 0x44u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c9650; }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x5cu), r0);
    _cfg_wr32((r8 + 0x8u), r0);
L_001c9650:;
    r0 = 0x5u;
    r0 = __h18_call_001ff830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c9678; }
    r0 = 0x6u;
    r0 = __h18_call_001ff830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c96b8; }
L_001c9678:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x28u), r0);
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001c96b8; }
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c96b8; }
    r0 = 0x1u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
L_001c96b8:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c96e8; }
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r8 + 0x8u), r0);
    r0 = 0x0u;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x28u), r0);
L_001c96e8:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9718; }
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r8 + 0x8u), r0);
    r0 = 0x0u;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x28u), r0);
L_001c9718:;
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r0) + (0x2u);
    r1 = (r0) + ((r0 >> 31u));
    r1 = (r1) & ~(0x1u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    _cfg_wr32((r8 + 0x8u), r0);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002b91c4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002d8fac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    s[0] = 0x3f800000u;
    s[1] = 0x3f000000u;
    s[2] = 0x0u;
    r1 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r1 + 0x2cu), s[0]);
    r1 = (r0) + ((r0 >> 31u));
    r1 = (r1) & ~(0x1u);
    r0 = (r0) - (r1);
    r0 = (r5) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x2cu), s[1]);
    s[1] = _cfg_rd32((r5 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x20u), s[1]);
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_001c979c; }
    r0 = (r5) + (0x1cu);
    s[1] = 0x41f00000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_001c979c:;
    r0 = s[1];
    r1 = 0x41700000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c97bc; }
    s[0] = _cfg_rd32((r5 + 0x1cu));
    s[1] = 0x3d5a740eu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x1cu), s[0]);
L_001c97bc:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_001c97d4; }
    s[0] = _cfg_rd32((r5 + 0x1cu));
    s[1] = 0x3d5a740eu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x1cu), s[0]);
L_001c97d4:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c9800; }
    r0 = 0x1u;
    r0 = __h18_call_0026f0d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x5cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001c98fc; }
L_001c9800:;
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x49u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001c9884; }
    r0 = 0x100016du;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c9840; }
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x28u), r0);
    r0 = __h18_call_002d8fac(r0, r1, r2, r3);
L_001c9840:;
    r6 = 0x1u;
    _cfg_wr8((r5 + 0x54u), r6);
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9874; }
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00299974(r0, r1, r2, r3); }
L_001c9874:;
    r0 = _cfg_rd32((r5 + 0x248u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c98a4; }
    goto L_001c9894;
L_001c9884:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x54u), r0);
    _cfg_wr8((r5 + 0x5cu), r0);
    goto L_001c98fc;
L_001c9894:;
    r0 = (r5) + (0x240u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x248u), r0);
L_001c98a4:;
    r0 = _cfg_rd8((r5 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c98e4; }
    { u32 _a = (r8 + 0x4u); u32 _wb = (r8 + 0x4u); r1 = _cfg_rd32(_a); r8 = _wb; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x248u));
    if (!Z) { r1 = 0x0u; }
    if (!Z) { goto L_001c98f8; }
    r1 = 0x5u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c98fc;
L_001c98e4:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x55u), r6);
    _cfg_wr8((r5 + 0x73u), r0);
    r0 = _cfg_rd32((r5 + 0x248u));
    r1 = 0x3u;
L_001c98f8:;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_001c98fc:;
    r0 = _cfg_rd8((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x49u));
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x37au), r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_001c9944; }
    r0 = __h18_call_0026b7ec(r0, r1, r2, r3);
    r1 = (r4) + (0x8u);
    r0 = 0x8u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001c9968;
L_001c9944:;
    /* nop/hint */
    r0 = __h18_call_0026b7ec(r0, r1, r2, r3);
    r1 = (r4) + (0x8u);
    _cfg_wr8((r4 + 0x72u), r5);
    r0 = 0x5u;
    _cfg_wr8((r4 + 0x73u), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x0u;
    r0 = __h18_call_002972e8(r0, r1, r2, r3);
L_001c9968:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca4a8;
L_001c997c:;
    r0 = 0x44de28u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r0 = (r5) + (0x128u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = (r5) + (0x1b4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x6cu), r0);
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x128u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c99f0; }
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x48u), r0); }
L_001c99f0:;
    /* nop/hint */
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001c9a14; }
    r0 = __h18_call_001a6c38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
L_001c9a14:;
    r0 = _cfg_rd8((r4 + 0x355u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca4a8; }
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x355u), r5);
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = (r4) + (0x8u);
    r0 = 0x4u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001ca4a8;
L_001c9a64:;
    r6 = 0x44de28u;
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r0 = (r5) + (0x128u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = (r5) + (0x1b4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x6cu), r0);
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x128u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9ad8; }
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x48u), r0); }
L_001c9ad8:;
    r0 = _cfg_rd8((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x37cu));
    r2 = 0x80u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b830(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x380u));
    /* nop/hint */
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x384u));
    r2 = 0x24d28u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002b85bc(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0xcu));
    r0 = 0x10u;
    r1 = 0x0u;
    _cfg_wr32((r6 + 0x8u), r2);
    goto L_001ca4a4;
L_001c9b54:;
    /* nop/hint */
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9b84; }
    r0 = _cfg_rd8((r4 + 0x355u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c9b84; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x355u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
L_001c9b84:;
    r6 = 0x44de28u;
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd8((r5 + 0x72u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c9bb0; }
    r0 = _cfg_rd32((r5 + 0x248u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8(r6, r0); }
    goto L_001c9cf0;
L_001c9bb0:;
    r0 = _cfg_rd8((r5 + 0x73u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c9c08; }
    r0 = _cfg_rd32((r5 + 0x78u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x78u), r0);
    r0 = _cfg_rd32((r5 + 0x248u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9c48; }
    r0 = _cfg_rd32((r5 + 0x78u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    r0 = 0x1u;
    if (!Z && (N == V)) { goto L_001c9c40; }
    r0 = __h18_call_0026b7ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c9c48;
L_001c9c08:;
    r0 = _cfg_rd8((r5 + 0x355u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c9cf0; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x73u), r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_0026b874(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x248u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x78u), r0);
    goto L_001c9cf0;
L_001c9c40:;
    /* nop/hint */
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
L_001c9c48:;
    /* nop/hint */
    r0 = __h18_call_0026b864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001c9cf0; }
    r0 = 0x1u;
    r0 = __h18_call_002972e8(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r7 = 0x1u;
    _cfg_wr8((r5 + 0x72u), r7);
    r0 = __h18_call_0026b854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_001c9cdc; }
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = (r0) + (0x24400u);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r1) + (0x30cu);
    r2 = 0x80u;
    r0 = (r5) + ((r0 << 7u));
    r0 = (r0) + (0x24cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = 0x4u;
    r0 = (r0) + (r5);
    _cfg_wr8((r0 + 0x34cu), r7);
    r0 = _cfg_rd32((r5 + 0x248u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001c9cf0;
L_001c9cdc:;
    /* nop/hint */
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x248u));
    r1 = 0x4u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_001c9cf0:;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca4a8; }
    r0 = _cfg_rd8((r4 + 0x355u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ca4a8; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002b85bc(r0, r1, r2, r3);
    r0 = 0x6u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001c9d28:;
    /* nop/hint */
    r0 = __h18_call_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r2 = 0xffu;
    r1 = 0xcu;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xcu;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = 0x7u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001c9d7c:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002cecd8(r0, r1, r2, r3); }
    r1 = 0x4dcu;
    r0 = (0x1c9dacu) + (0x3b0u);
    r0 = r0;
    r5 = 0x1u;
    r1 = 0x100u;
    r3 = 0x80u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r6 = 0x44de28u;
    r1 = 0x4ddu;
    _cfg_wr32((r6 + 0x10u), r0);
    r0 = (0x1c9ddcu) + (0x380u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x8u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x14u), r0);
    r1 = 0x4deu;
    r0 = (0x1c9e04u) + (0x358u);
    r0 = r0;
    r7 = 0x24d28u;
    r1 = 0x100u;
    r2 = 0x0u;
    r3 = r7;
    r0 = r1;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x18u), r0);
    /* nop/hint */
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r6 + 0x10u));
    r2 = 0x80u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b830(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r6 + 0x18u));
    r2 = r7;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x37cu));
    r2 = 0x80u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b830(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x380u));
    /* nop/hint */
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x384u));
    r2 = r7;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca3f4;
L_001c9ec4:;
    /* nop/hint */
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9ef8; }
    r1 = 0x44de28u;
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (r1);
    r0 = _cfg_rd8((r0 + 0x34cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00299974(r0, r1, r2, r3); }
L_001c9ef8:;
    r8 = 0x44de28u;
    r5 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd8((r5 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x71u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001c9f34; }
    r0 = __h18_call_002feba4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca238; }
    r0 = _cfg_rd8((r5 + 0x72u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca070; }
    goto L_001ca238;
L_001c9f34:;
    r0 = _cfg_rd32((r5 + 0x248u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001ca29c; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001c9f88; }
    r0 = 0x1u;
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x55u), r0);
    _cfg_wr8((r5 + 0x54u), r0);
    _cfg_wr8((r5 + 0x5cu), r0);
    _cfg_wr8((r5 + 0x72u), r0);
    r0 = 0xa8u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca29c;
L_001c9f88:;
    /* nop/hint */
    r0 = __h18_call_002122e0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002972e8(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x55u), r0);
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x37cu));
    r2 = 0x80u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b830(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x380u));
    /* nop/hint */
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x384u));
    r2 = 0x24d28u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x248u));
    r1 = 0x1u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r0 + 0x3u), r1);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr16(r0, r1);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x379u));
    _cfg_wr8((r0 + 0x2u), r1);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a1954(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b734(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x20u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_00322f0c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca29c;
L_001ca070:;
    r0 = _cfg_rd32((r5 + 0x248u));
    r1 = 0x2u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r6 = 0x1u;
    _cfg_wr8((r5 + 0x72u), r6);
    _cfg_wr8((r5 + 0x355u), r6);
    r0 = __h18_call_0026b844(r0, r1, r2, r3);
    r2 = _cfg_rd32((r8 + 0x8u));
    r1 = r0;
    r2 = (r5) + ((r2 << 7u));
    r3 = (r2) + (0x24cu);
    r2 = 0x80u;
    r0 = r3;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r2 = 0xeu;
    r1 = (r5) + (r0);
    r0 = (r5) + ((r0 << 7u));
    _cfg_wr8((r1 + 0x34cu), r6);
    r6 = _cfg_rd32((r5 + 0x350u));
    r7 = (r0) + (0x24cu);
    r0 = _cfg_rd32((r0 + 0x25eu));
    r1 = (r7) + (0x30u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r7 + 0x16u));
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = _cfg_rd32((r7 + 0x1au));
    _cfg_wr32((r6 + 0x8u), r0);
    r0 = _cfg_rd16((r7 + 0x1eu));
    _cfg_wr16((r6 + 0xcu), r0);
    r0 = _cfg_rd32((r7 + 0x3eu));
    _cfg_wr32((r6 + 0xeu), r0);
    r0 = _cfg_rd32((r7 + 0x42u));
    _cfg_wr32((r6 + 0x12u), r0);
    r0 = _cfg_rd32((r7 + 0x46u));
    _cfg_wr32((r6 + 0x16u), r0);
    r0 = _cfg_rd16((r7 + 0x4au));
    _cfg_wr16((r6 + 0x1au), r0);
    r0 = (r6) + (0x1cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd16((r7 + 0x24u));
    r1 = r7;
    _cfg_wr16((r6 + 0x2au), r0);
    r0 = _cfg_rd16((r7 + 0x26u));
    _cfg_wr16((r6 + 0x2cu), r0);
    r0 = _cfg_rd32((r7 + 0x20u));
    _cfg_wr32((r6 + 0x30u), r0);
    r0 = (r6) + (0x4cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r7 + 0x4cu));
    _cfg_wr8((r6 + 0x76u), r0);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r0 = (r0) + (0x54u);
    r1 = r7;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca19c;
L_001ca19c:;
    r0 = _cfg_rd32((r5 + 0x350u));
    r0 = __h18_call_0029a384(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r5) + ((r0 << 7u));
    r0 = _cfg_add_f(r0, 0x24cu, N, Z, C, V);
    if (Z) { goto L_001ca1c4; }
    r0 = _cfg_rd8((r0 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0026b810(r0, r1, r2, r3);
L_001ca1c4:;
    r0 = 0x0u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = _cfg_rd16((r0 + 0x8u));
    r0 = 0x1u;
    r0 = __h18_call_002998d8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = _cfg_rd16((r0 + 0xau));
    r0 = 0x2u;
    r0 = __h18_call_002998d8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = _cfg_rd16((r0 + 0x6u));
    r0 = 0x0u;
    r0 = __h18_call_002998d8(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002972e8(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001ca238:;
    r0 = _cfg_rd8((r5 + 0x355u));
    r6 = (r5) + (0x300u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca268; }
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca268; }
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x355u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
L_001ca268:;
    r0 = _cfg_rd32((r5 + 0x248u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r6 + 0x55u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001ca29c; }
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x1u), r1);
    _cfg_wr8((r5 + 0x54u), r0);
    _cfg_wr8((r5 + 0x55u), r0);
    _cfg_wr8((r5 + 0x5cu), r0);
    _cfg_wr8((r5 + 0x72u), r0);
L_001ca29c:;
    r0 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca2fc; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r3 = (r4) + (0x8u);
    r1 = 0x9u;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x71u), r0);
    r1 = 0x2u;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x128u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1b4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca4a8;
L_001ca2fc:;
    r0 = _cfg_rd8((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ca4a8; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r3 = (r4) + (0x8u);
    r1 = 0x2u;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x37au), r0);
    r1 = 0x51u;
    r0 = 0x36u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x40u), r0);
    r1 = 0x52u;
    r0 = 0x36u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
    /* nop/hint */
    goto L_001ca4a8;
L_001ca350:;
    r0 = 0x44de28u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x64u), r0);
    r0 = (r5) + (0x128u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = (r5) + (0x1b4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x6cu), r0);
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x128u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x1b4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca3c4; }
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x48u), r0); }
L_001ca3c4:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001ca4a8; }
    goto L_001ca3f4;
L_001ca3e0:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
L_001ca3f4:;
    r0 = 0x10u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001ca404:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x360u)); }
    if (Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = __h18_call_00202e38(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    goto L_001ca4a8;
L_001ca430:;
    /* nop/hint */
    r0 = __h18_call_00322d70(r0, r1, r2, r3);
    r0 = 0x12u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001ca448:;
    /* nop/hint */
    r0 = __h18_call_002feb94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = 0x13u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001ca46c:;
    /* nop/hint */
    r0 = __h18_call_00224ae0(r0, r1, r2, r3);
    r0 = 0x14u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001ca4a8;
L_001ca484:;
    /* nop/hint */
    r0 = __h18_call_001b0ae8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca4a8; }
    r0 = __h18_call_002db990(r0, r1, r2, r3);
    r0 = 0x15u;
    r1 = 0x0u;
L_001ca4a4:;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_001ca4a8:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001ca4b0:;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x1u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r5 = 0x44de28u;
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca4f8; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
L_001ca4f8:;
    r0 = (~(0x0u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

extern "C" {
    void func_00297704(const char* path, void* out, u32 a2);                  // 0x00297704
    void func_002c4e28(s32 id);                                                 // 0x002c4e28
    void func_002a6214(s32 id, s32 a1);                                         // 0x002a6214
    void func_002976ac(s32 id);                                                 // 0x002976ac
    u32  func_0029a2d0(const char* path, s32 a1);                               // 0x0029a2d0
    void func_002c3344(void* slot);                                             // 0x002c3344
    void func_002c32f8(void* slot, u32 w, u32 h, u32 a3, u32 a4, u32 a5,
                       u32 a6, u32 a7, u32 a8, u32 a9, u32 a10);                // 0x002c32f8
    void func_002bdb2c(void* obj, s32 a1, s32 a2, void* slot, s32 a4, f32 f);   // 0x002bdb2c
    void func_002bf0a8(void* obj, s32 a1, s32 a2, s32 a3, void* slot,
                       s32 a5, f32 f);                                          // 0x002bf0a8
    void func_002bdac0(void* obj, s32 a1, s32 a2);                              // 0x002bdac0
    void func_002b8b78(s32 a0);                                                 // 0x002b8b78
}

// DECOMP_FUNC(0x00202950, 1256)
void func_001c8d28(void* p) {
    __h18_lift_001c8d28(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}

void saveLoadUI_Calc(void*) {
    static constexpr u32 kSlotSize = 0x24D28;
    static constexpr u32 kTargetW = 0x00405F58;

    auto* const mgr_bytes = reinterpret_cast<u8*>(&g_SaveLoadUIManager);
    mgr_bytes[0] = 0;
    mgr_bytes[1] = 0;

    auto* const work = static_cast<SaveLoadUIWork*>(
        AsdMem_Alloc(0x10000, 0x100, 0, sizeof(SaveLoadUIWork), 1));
    g_SaveLoadUIManager.work = work;
    auto* const raw = reinterpret_cast<u8*>(work);
    raw[0x04] = 0;

    void* const calc_task = AsdTask_CreateCalc(
        "SAVELOAD_UI C",
        2,
        0,
        0,
        func_001c8d28,
        reinterpret_cast<void*>(&func_00214960),
        0);
    work->calc_task = calc_task;

    AsdTask_CreateDraw(
        "SAVELOAD_UI UD",
        0x7F,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x001ED8B4),
        0,
        0,
        calc_task);
    AsdTask_CreateDraw(
        "SAVELOAD_UI UDD",
        0xDD,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x001ED8B4),
        0,
        0,
        calc_task);
    AsdTask_CreateDraw(
        "SAVELOAD_UI D",
        0xE8,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x00214964),
        0,
        0,
        calc_task);

    *reinterpret_cast<u32*>(raw + 0x08) = 0;
    *reinterpret_cast<u32*>(raw + 0x0C) = 0;
    *reinterpret_cast<u32*>(mgr_bytes + 0x0C) = *reinterpret_cast<const u32*>(mgr_bytes + 0x08);

    void* const buf_a = engine_func_002c54f0(0x100, 0x100, 0, 0x80, 1);
    *reinterpret_cast<void**>(raw + 0x37C) = buf_a;
    void* const buf_b = engine_func_002c54f0(0x100, 0x100, 0, 8, 1);
    *reinterpret_cast<void**>(raw + 0x380) = buf_b;
    void* const buf_c = engine_func_002c54f0(0x100, 0x100, 0, kSlotSize, 1);
    *reinterpret_cast<void**>(raw + 0x384) = buf_c;

    ui_func_002bcf58(buf_a, ui_func_0026b844(), 0x80);
    ui_func_002adb40(buf_b, ui_func_0026b830());
    ui_func_002bcf58(buf_c, ui_func_002c0b94(), kSlotSize);
    ui_func_002bcf58(raw + 0x364, ui_func_002c0b94() + 8, 0x0E);

    *reinterpret_cast<u32*>(raw + 0x240) = 0;
    *reinterpret_cast<u32*>(raw + 0x244) = 0;
    *reinterpret_cast<u32*>(raw + 0x248) = 0;
    func_00297704("saveLoadUI/saveloadUI.bf", raw + 0x240, 0);
    func_00297704("saveLoadUI/saveloadUI.mbm", raw + 0x244, 0);

    func_002c4e28(0x36);
    func_002a6214(0x36, 0);
    func_002976ac(0x3D);
    *reinterpret_cast<u32*>(raw + 0x360) = func_0029a2d0("player/pl_dammy.bam", 7);

    *reinterpret_cast<f32*>(raw + 0x374) = 0.5f;
    *reinterpret_cast<u32*>(raw + 0x18) = *reinterpret_cast<const u32*>(mgr_bytes + 0x08);
    raw[0x28] = 0;
    *reinterpret_cast<f32*>(raw + 0x1C) = 1.0f;
    *reinterpret_cast<u32*>(raw + 0x24) = 0;
    *reinterpret_cast<f32*>(raw + 0x38) = 0.0f;
    *reinterpret_cast<f32*>(raw + 0x3C) = 0.0f;
    raw[0x48] = 0;
    raw[0x54] = 0;
    raw[0x55] = 0;
    raw[0x73] = 0;
    raw[0x72] = 0;
    *reinterpret_cast<u32*>(raw + 0x60) = 4;
    *reinterpret_cast<u32*>(raw + 0x58) = 0;
    raw[0x354] = 0;
    raw[0x37A] = 0;
    raw[0x355] = 0;
    *reinterpret_cast<u32*>(raw + 0x6C) = 0x320;
    *reinterpret_cast<u32*>(raw + 0x68) = 0x280;
    *reinterpret_cast<u32*>(raw + 0x64) = 0x140;
    *reinterpret_cast<u32*>(raw + 0x35C) = 0;
    raw[0x5C] = 0;
    raw[0x70] = 0;
    raw[0x71] = 0;
    *reinterpret_cast<f32*>(raw + 0x20) = 30.0f;
    *reinterpret_cast<f32*>(raw + 0x1C) = 0.0f;
    *reinterpret_cast<f32*>(raw + 0x2C) = 0.5f;
    *reinterpret_cast<f32*>(raw + 0x30) = 0.5f;

    func_002c3344(raw + 0x7C);
    func_002c32f8(raw + 0x7C, kTargetW - 0x3C, 0x3C, 0, 0, 0, 0, 0, 0, kTargetW, 0xE0);
    func_002bdb2c(raw + 0x9C, 0x36, 1, raw + 0x7C, 0xC9, 1.0f);
    func_002bf0a8(raw + 0x128, 0x36, 0x51, 2, raw + 0x7C, 2, 1.0f);
    func_002bf0a8(raw + 0x1B4, 0x36, 0x52, 2, raw + 0x7C, 2, 1.0f);
    func_002bdac0(raw + 0x9C, 1, 0);
    func_002bdac0(raw + 0x128, 3, 0);
    func_002bdac0(raw + 0x1B4, 4, 0);
    func_002b8b78(0xA8);
    AsdMem_Zero(raw + 0x24C, 0x80);
    AsdMem_Zero(raw + 0x2CC, 0x80);
    raw[0x34C] = 0;
    raw[0x34D] = 0;
    *reinterpret_cast<void**>(raw + 0x350) = engine_func_002c54f0(0x100, 0x100, 0, 0x8C, 1);
    *reinterpret_cast<u32*>(raw + 0x18) = *reinterpret_cast<const u32*>(mgr_bytes + 0x08);
    raw[0x378] = 0;
}

// DECOMP_FUNC(0x0026b874, 304)


// ============================================================================
// SaveLoadProcess: Threaded Save/Load I/O Stream Manager
// ============================================================================

void* SaveLoadProcess_Init(void* arg) {
    u8* const proc = static_cast<u8*>(AsdMem_Alloc(0x100, 0x100, 0, 0x18, 1));
    ui_func_0026b7ec(1);
    camp_func_002594cc(1);
    ui_func_002594ac(1);
    *reinterpret_cast<u32*>(proc + 0x08) = 0;

    const u8* const sys_work = ui_func_002c0b94();
    const u8 sys_flag = sys_work[0x03];
    *reinterpret_cast<u32*>(proc + 0x10) = (sys_flag == 0) ? 1u : static_cast<u32>(sys_flag);

    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);
    mgr[0x03] = 0;
    mgr[0x04] = 0;
    *reinterpret_cast<u32*>(mgr + 0x08) = 0;
    *reinterpret_cast<u16*>(mgr + 0x06) = 0;

    void* const task = AsdTask_CreateCalc(
        "Load",
        2,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(&SaveLoadProcess_Step),
        reinterpret_cast<void*>(&ui_func_00324d6c),
        static_cast<u32>(reinterpret_cast<uintptr_t>(proc)));
    *reinterpret_cast<void**>(proc + 0x00) = task;
    ui_func_001ec8e4(task, 0x80000, 0);

    *reinterpret_cast<u32*>(proc + 0x10) = static_cast<u32>(reinterpret_cast<uintptr_t>(arg));
    mgr[0x00] = 0;
    mgr[0x01] = 0;
    mgr[0x02] = 0;
    *reinterpret_cast<s32*>(proc + 0x04) = 4;
    return *reinterpret_cast<void**>(proc + 0x00);
}
// DECOMP_FUNC(0x002ef9ac, 420)


// DECOMP_FUNC(0x002ef9ac, 420)
s32 SaveLoadProcess_Step(void*) {
    static constexpr u32 kBufferSize = 0x24DB0;
    static constexpr u32 kHeaderSize = 0x80;
    static constexpr u32 kMidSize = 0x08;
    static constexpr u32 kPayloadSize = 0x24D28;

    u8* const proc = ui_func_002c0ac8();
    auto* const state = reinterpret_cast<s32*>(proc + 0x04);
    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);

    switch (*state) {
    case 4: {
        *reinterpret_cast<u32*>(proc + 0x0C) = kBufferSize;
        void* const buf = engine_func_002c54f0(0x100, 0x100, 0, kBufferSize, 1);
        *reinterpret_cast<void**>(proc + 0x08) = buf;
        SaveLoad_Thread_func_00247c64(
            3, 0, *reinterpret_cast<const u32*>(proc + 0x10), buf,
            *reinterpret_cast<const u32*>(proc + 0x0C));
        *state = 5;
        return 0;
    }
    case 5: {
        if (script_vm_func_001a1bf8() == 1) {
            if (SearchWin_Dismiss()) {
                *state = 7;
                return 0;
            }
            const auto* const buf = *reinterpret_cast<const u8* const*>(proc + 0x08);
            ui_func_002bcf58(ui_func_0026b844(), buf, kHeaderSize);
            ui_func_002adb40(ui_func_0026b830(), buf + kHeaderSize);
            ui_func_002bcf58(ui_func_002c0b94(), buf + kHeaderSize + kMidSize, kPayloadSize);
            ui_func_002c0b94()[3] = static_cast<u8>(*reinterpret_cast<const u32*>(proc + 0x10));
            ui_func_0026b734();
            *state = 6;
        }
        return 0;
    }
    case 6:
        mgr[3] = 1;
        mgr[0] = 1;
        return -1;
    case 7:
        mgr[3] = 0;
        mgr[0] = 1;
        return -1;
    default:
        return 0;
    }
}
// DECOMP_FUNC(0x002efb50, 456)
s32 SaveLoadProcess_Write(void*) {
    static constexpr u32 kBufferSize = 0x24DB0;
    static constexpr u32 kHeaderSize = 0x80;
    static constexpr u32 kMidSize = 0x08;
    static constexpr u32 kPayloadSize = 0x24D28;

    u8* const proc = ui_func_002c0ac8();
    auto* const state = reinterpret_cast<s32*>(proc + 0x04);
    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);

    switch (*state) {
    case 0: {
        *reinterpret_cast<u32*>(proc + 0x0C) = kBufferSize;
        auto* const buf = static_cast<u8*>(
            AsdMem_Alloc(0x100, 0x100, 0, kBufferSize, 1));
        *reinterpret_cast<u8**>(proc + 0x08) = buf;
        ui_func_002e0c54();
        ui_func_002c0b94()[3] = static_cast<u8>(*reinterpret_cast<const u32*>(proc + 0x10));
        engine_func_002c5ff4(buf, ui_func_0026b844(), kHeaderSize);
        ui_func_002adb40(buf + kHeaderSize, ui_func_0026b830());
        u8* const payload = buf + kHeaderSize + kMidSize;
        ui_func_002bcf58(payload, ui_func_002c0b94(), kPayloadSize);
        *reinterpret_cast<u16*>(payload) = 3;
        payload[2] = proc[0x14];
        ui_func_0026b734();
        SaveLoad_Thread_func_00247c64(
            2, 0, *reinterpret_cast<const u32*>(proc + 0x10), buf,
            *reinterpret_cast<const u32*>(proc + 0x0C));
        *state = 1;
        return 0;
    }
    case 1: {
        if (script_vm_func_001a1bf8() == 1) {
            const bool dismissed = SearchWin_Dismiss();
            engine_func_002c4360(*reinterpret_cast<void**>(proc + 0x08));
            *reinterpret_cast<void**>(proc + 0x08) = nullptr;
            *state = dismissed ? 3 : 2;
        }
        return 0;
    }
    case 2:
        mgr[1] = 1;
        mgr[4] = 1;
        return -1;
    case 3:
        mgr[1] = 1;
        mgr[4] = 0;
        return -1;
    default:
        return 0;
    }
}
// DECOMP_FUNC(0x00322d70, 412)
void* SaveLoadProcess_Read(void*) {
    auto* const proc = static_cast<u8*>(
        AsdMem_Alloc(0x100, 0x100, 0, sizeof(SaveLoadProcess), 1));
    ui_func_0026b7ec(1);
    camp_func_002594cc(1);
    ui_func_002594ac(1);
    *reinterpret_cast<void**>(proc + 0x08) = nullptr;

    const u32 slot = ui_func_002c0b94()[3];
    *reinterpret_cast<u32*>(proc + 0x10) = (slot == 0) ? 1u : slot;

    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);
    mgr[3] = 0;
    mgr[4] = 0;
    *reinterpret_cast<u32*>(mgr + 8) = 0;
    *reinterpret_cast<u16*>(mgr + 6) = 0;
    mgr[0] = 0;
    mgr[1] = 0;
    mgr[2] = 0;

    void* const task = AsdTask_CreateCalc(
        "Boot", 2, 0, 0, camp_func_002ef890,
        reinterpret_cast<void*>(&ui_func_00324d6c),
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(proc)));
    *reinterpret_cast<void**>(proc + 0x00) = task;
    ui_func_001ec8e4(task, 0x80000, 0);

    AsdTask_CreateDraw(
        "Boot UpDraw", 0x81, 0, 0, ui_func_00311350, 0, 0,
        *reinterpret_cast<void**>(proc + 0x00));
    AsdTask_CreateDraw(
        "Boot UpDraw_R", 0xDF, 0, 0, ui_func_00311350, 0, 0,
        *reinterpret_cast<void**>(proc + 0x00));

    *reinterpret_cast<u32*>(proc + 0x04) = 8;
    return *reinterpret_cast<void**>(proc + 0x00);
}
// DECOMP_FUNC(0x00322f0c, 304)
void* SaveLoadProcess_Close(u32 slot, u8 flag) {
    auto* const proc = static_cast<u8*>(
        AsdMem_Alloc(0x100, 0x100, 0, sizeof(SaveLoadProcess), 1));
    ui_func_0026b7ec(1);
    camp_func_002594cc(1);
    ui_func_002594ac(1);
    *reinterpret_cast<void**>(proc + 0x08) = nullptr;

    const u32 cur_slot = ui_func_002c0b94()[3];
    *reinterpret_cast<u32*>(proc + 0x10) = (cur_slot == 0) ? 1u : cur_slot;

    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);
    mgr[3] = 0;
    mgr[4] = 0;
    *reinterpret_cast<u32*>(mgr + 8) = 0;
    *reinterpret_cast<u16*>(mgr + 6) = 0;
    mgr[0] = 0;
    mgr[1] = 0;
    mgr[2] = 0;

    *reinterpret_cast<u32*>(proc + 0x10) = slot;
    void* const task = AsdTask_CreateCalc(
        "Save", 2, 0, 0,
        reinterpret_cast<void (*)(void*)>(SaveLoadProcess_Write),
        reinterpret_cast<void*>(&ui_func_00324d6c),
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(proc)));
    *reinterpret_cast<void**>(proc + 0x00) = task;
    ui_func_001ec8e4(task, 0x80000, 0);

    *reinterpret_cast<u32*>(proc + 0x04) = 0;
    proc[0x14] = flag;
    return *reinterpret_cast<void**>(proc + 0x00);
}

} // namespace smt4::ui
