#include "ui/ui_runtime.h"
#include "engine/asd_symbols.h"
#include "script/script_extras.h"
#include <cstring>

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

extern "C" u32 __h18_call_0011b374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0011b374"); // 0x0011b374
extern "C" u32 __h18_call_0028f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f460"); // 0x0028f460
extern "C" u32 __h18_call_0028f5a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f5a8"); // 0x0028f5a8
extern "C" u32 __h18_call_0028f758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028f758"); // 0x0028f758
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00290a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00290a68"); // 0x00290a68
extern "C" u32 __h18_call_00299084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299084"); // 0x00299084
extern "C" u32 __h18_call_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990bc"); // 0x002990bc
extern "C" u32 __h18_call_002990dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990dc"); // 0x002990dc
extern "C" u32 __h18_call_0029af60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029af60"); // 0x0029af60
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b792c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b792c"); // 0x002b792c
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bcfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bcfcc"); // 0x002bcfcc
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be548"); // 0x002be548
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_00333be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00333be8"); // 0x00333be8



extern "C" u32 __h18_call_001e18dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e18dc"); // 0x001e18dc
extern "C" u32 __h18_call_001e1900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e1900"); // 0x001e1900
extern "C" u32 __h18_call_00219780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00219780"); // 0x00219780
extern "C" u32 __h18_call_0024c564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c564"); // 0x0024c564
extern "C" u32 __h18_call_0024fa94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024fa94"); // 0x0024fa94
extern "C" u32 __h18_call_0024faa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024faa4"); // 0x0024faa4
extern "C" u32 __h18_call_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90"); // 0x00256c90
extern "C" u32 __h18_call_00256ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256ffc"); // 0x00256ffc
extern "C" u32 __h18_call_002571c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002571c8"); // 0x002571c8
extern "C" u32 __h18_call_0025741c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025741c"); // 0x0025741c
extern "C" u32 __h18_call_002575a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002575a8"); // 0x002575a8
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_00281adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00281adc"); // 0x00281adc
extern "C" u32 __h18_call_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c"); // 0x002a2f1c
extern "C" u32 __h18_call_002a37dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a37dc"); // 0x002a37dc
extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610
extern "C" u32 __h18_call_002c7cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c7cc4"); // 0x002c7cc4


namespace smt4::ui {

using engine::Npc2dLayoutNode;

UiPartRenderState g_UiPartRenderState{};        // 0x004EA81C (BSS)

namespace {

// Canonical 0x002BF6D0 returns `const void*`; this TU uses the
// offset-compatible Npc2dLayoutNode view.
inline const Npc2dLayoutNode* LayoutNode(u32 group, u32 node) {
    return static_cast<const Npc2dLayoutNode*>(UiLayout_GetNode(group, node));
}

// ---------------------------------------------------------------------------
// Shared ABI declarations (one per binary address; canonical spellings).
// ---------------------------------------------------------------------------

extern "C" {
    extern u8* g_AsdGpuState;                                                   // 0x0044EA00

    void* Camp_GetMainWork();                                                   // 0x00262a44
    s32   UiAnimSprite_GetPosX(const UiAnimSprite* sprite);                     // 0x002bef7c
    s32   UiAnimSprite_GetPosY(const UiAnimSprite* sprite);                     // 0x002bef70
    f32   UiGpu_TransformCoord(u8* gpu_state, f32 scale);                       // 0x002ba46c
    void  UiSprite_DrawNode(u32 screen, u32 group, u32 node,
                            s32 x, s32 y, s32 prio);                            // 0x002bf460
    void  UiSprite_DrawPanel(u32 screen, u32 group, u32 panel,
                             s32 x, s32 y, s32 prio);                           // 0x002bf558
    void  UiFont_FormatString(char* dst, const char* fmt, ...);                 // 0x002be7fc
    void  UiFont_DrawText(u32 font_id, u32 rgba, const char* text,
                          f32 x, f32 y, f32 scale_x, f32 rot, f32 scale_y);     // 0x002be77c
    void  UiFont_DrawFormatted(u32 screen, s32 x, s32 y, s32 mode, s32 width,
                               s32 prio, const char* fmt, s32 value);           // 0x002be16c
    void  UiSprite_SetGlobalAlpha(f32 alpha);                                   // 0x002bf710

    s32   UiListCursor_GetRowCount(const UiListCursor* cursor);                 // 0x0029f0f4
    s32   UiListCursor_GetSelectedRow(const UiListCursor* cursor);              // 0x0029f248
    s32   UiListCursor_GetScrollOffset(const UiListCursor* cursor);             // 0x0029f260
    void  UiListCursor_InitFromRow(u16 row_id, UiListCursor* cursor);           // 0x0029df14
    s32   UiListCursor_CountPartySlots(const UiListCursor* cursor);             // 0x0029cb94
    s32   UiList_CountActiveRows(const void* list);                             // 0x0029d8e4

    s32   UiArray_ContainsU16(const u16* values, s32 count, u16 value);         // 0x0029d080
    s32   UiTouch_GetRegionTouchState(s16 handle);                              // 0x0029d8fc
    void  UiScissor_SetRect(s32 x, s32 y, s32 w, s32 h, s32 enable);            // 0x0029a418
    void  UiScrollBar_Draw(UiListCursor* cursor, s32 x, s32 y, u32 group,
                           s32 up_h, s32 down_h, s32 a6, s32 a7, s32 a8,
                           s32 a9, s32 a10, s32 btn_h, s32 up_h2,
                           s32 down_h2, s32 prio, s32 a15);                     // 0x00290c38

    void  UiSkill_DrawItemIconAndCount(s32 item_id, s32 x, s32 y,
                                       s32 prio, s32 a4);                       // 0x002b6a98
    // 5th/6th arguments are the integer draw-bars gate and row offset.
    void  UiParty_DrawDemonBars(s16 demon_id, s32 x, s32 y, s32 prio,
                                s32 draw_bars, s32 a5);                         // 0x002b6f74
    s32   Party_GetDemonActiveIndex(s16 demon_id);                              // 0x0029abc0
    const char* Item_GetNameString(u16 item_id);                                // 0x002bcff0
    const char* Item_GetShortNameString(u16 item_id);                           // 0x002bd258
    const char* Item_GetDescriptionString(u16 item_id, s32 mode);                // 0x002bd020

    // Quest UI helpers (0x00197D2C call graph).
    void* Quest_GetRow(u16 quest_id);                                           // 0x002b6700
    bool  Quest_IsNew(u16 quest_id);                                            // 0x002990bc
    bool  Quest_IsCompleted(u16 quest_id);                                      // 0x00299084
    bool  Quest_IsExpired(u16 quest_id);                                        // 0x0028f460
    bool  Quest_IsRewardKnown(u16 quest_id);                                    // 0x0028f5a8
    const char* Quest_GetTitle(u16 quest_id);                                   // 0x002bcfcc
    const char* Quest_GetDescription(u16 quest_id);                             // 0x0011b374
    const char* Quest_GetObjectiveName(u16 entry_id);                           // 0x002be828
    const char* Quest_GetRewardItemName(u16 item_id);                           // 0x00333be8
    const u8* Quest_GetFlagTable();                                             // 0x002adf14
    s32   Quest_GetTrackedId();                                                 // 0x00290694
    void  Quest_DrawObjectiveIcon(u16 entry_id, s32 x, s32 y, s32 prio);        // 0x002be548
    void  Quest_DrawIcon(u16 quest_id, s32 x, s32 y, s32 prio);                 // 0x0029af60
    f32   Quest_MeasureText(const char* text, s32 mode);                        // 0x0028f758
    void  Quest_FormatReward(char* dst, u16 reward_id);                         // 0x00290a68
    bool  Quest_GetRewardEntry(u16 quest_id, s32 index, void* out);             // 0x002990dc
    void  Quest_DrawRewardRow(void* object, f32 value);                         // 0x002b9708
    void* Tbb_GetGlobalSubTable(u32 group, s32 index);                          // 0x002c0ec4
    void* Tbb_GetPayloadData(void* sub_table);                                  // 0x002c0e9c
    u32   Tbb_GetRowCount(void* sub_table);                                     // 0x002c0e4c

    // Common render helpers (0x00267FB0 call graph).
    void  UiPart_GetBufferAttrib(void* handle, s32 kind, void* out);            // 0x002575a8
    void  UiPart_GetVector(void* part, void* out);                              // 0x0024faa4
    void  UiPart_GetMatrix(void* part, void* out);                              // 0x0024fa94
    void  UiPart_GetSceneMatrix(void* out);                                     // 0x002a2f1c
    void* UiPart_EndScene(void* part);                                          // 0x00219780
    void* UiPart_SetupTexture(void* object, s32 mode);                          // 0x001e18dc
    void  UiPart_FlushTexture(void* object);                                    // 0x00269758
    void  UiPart_SubmitA(u32 handle, u32 color);                                // 0x001e1900
    void  UiPart_SubmitB(u32 handle);                                           // 0x0024c564
    void  UiPart_SubmitC(u32 handle, u32 color);                                // 0x002a37dc
    void  UiPart_SubmitD(u32 handle);                                           // 0x00281adc
    void  UiPart_DrawDirect(void* context);                                     // 0x002c7cc4
    void  UiPart_SetupParams(void* object);                                     // 0x002571c8
    void  UiPart_GetParams(void* object, void* out);                            // 0x00256ffc
    void  UiPart_PackUV(u32 handle);                                            // 0x0025741c
    void  UiPart_Submit(u32 handle, u16 id);                                    // 0x00256c90

    // Fusion/quest UI helpers.
    void  UiAnimSprite_DrawAt(u32 handle, s32 x, s32 y, s32 prio,
                              s32 frame, s32 index, f32 scale);                 // 0x002b792c
    void  Item_DrawDescriptionIcon(u16 item_id, s32 x, s32 y, s32 prio);        // 0x00258308
    void  Item_BuildFusionPairList(u16 item_id, u8 count, const u16* source,
                                   void* out, s32 mode);                        // 0x0026ac34
}

// ---------------------------------------------------------------------------
// 0x00267FB0 helpers
// ---------------------------------------------------------------------------

/** The UI render-mode ring lives at `g_AsdGpuState + 0x1000 + slot_offset`:
 *  the quest preview and the fusion row use 0x2AC (0x001985A4 / 0x001F1020),
 *  while the fusion selected-detail scissor path uses 0x30C (0x001F1784 /
 *  0x001F1840).  The low word is the ring cursor, the value is stored at
 *  +8+index*4 and the +0x1C callback runs when the slot changes or +0x18 is
 *  set. */
void GpuModeSlotSet(u32 slot_offset, u32 value) {
    u8* slot = g_AsdGpuState + 0x1000 + slot_offset;
    const u32 index = *reinterpret_cast<u32*>(slot);
    u32* entry = reinterpret_cast<u32*>(slot + 8 + index * 4);
    const u32 old = *entry;
    *entry = value;
    if (*reinterpret_cast<u8*>(slot + 0x18) != 0 || old != value) {
        reinterpret_cast<void (*)()>(
            *reinterpret_cast<u32*>(slot + 0x1C))();
        *reinterpret_cast<u8*>(slot + 0x18) = 0;
    }
}

/** 0x002575A8 fills {pointer, stride}; every loop advances the pointer by
 *  `stride` (`ldm r7,{r1,r2}` / `add r1,r1,r2`, 0x00268488..0x00268490). */
struct UiBufferCursor {
    u8* ptr;
    u32 stride;
};
static_assert(offsetof(UiBufferCursor, ptr) == 0x00);
static_assert(offsetof(UiBufferCursor, stride) == 0x04);
static_assert(sizeof(UiBufferCursor) == 0x08);

void Buffer_Advance(UiBufferCursor& cursor) {
    cursor.ptr += cursor.stride;
}

u32 FloatToByte(f32 value) {
    return static_cast<u32>(value * 255.0f);            // vcvt.u32.f32 + *1/255
}

/** ARGB word -> four floats in A,R,G,B order; the prologue at
 *  0x00267FC8..0x0026801C extracts the four bytes and scales by 1/255
 *  (0x3B808081). */
void UnpackColor(u32 color, f32 out[4]) {
    const f32 k = 0x3B808081u ? 0.0039215688593685627f : 0.0f;
    out[0] = static_cast<f32>((color >> 24) & 0xFF) * k;
    out[1] = static_cast<f32>((color >> 16) & 0xFF) * k;
    out[2] = static_cast<f32>((color >> 8) & 0xFF) * k;
    out[3] = static_cast<f32>(color & 0xFF) * k;
}

u32 ByteSwap32(u32 value) {
    return ((value >> 24) & 0xFF) | ((value >> 8) & 0xFF00) |
           ((value << 8) & 0xFF0000) | ((value << 24) & 0xFF000000);
}

u32 PackColor(const f32 in[4]) {
    return (FloatToByte(in[0]) << 24) | (FloatToByte(in[1]) << 16) |
           (FloatToByte(in[2]) << 8) | FloatToByte(in[3]);
}

/** Column-major 4x4 * 4-vector; the multiply at 0x002681E4..0x00268278 reads
 *  matrix slots 0x00..0x3C and writes the result back through r2. */
void TransformVector(const f32 m[16], const f32 v[4], f32 out[4]) {
    out[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
    out[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
    out[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];
    out[3] = m[3] * v[0] + m[7] * v[1] + m[11] * v[2] + m[15] * v[3];
}

/** Signed bit-pattern wrap of an angle into (-pi, pi].  The listing compares
 *  the raw float word against 0x40490FDB / 0xC0490FDB and adds/subtracts
 *  0x40C90FDB in a loop (0x002682E8..0x002684CC, 0x00268A6C..0x00268E40). */
f32 NormalizeAngle(f32 angle) {
    const s32 pi_bits     = static_cast<s32>(0x40490FDBu);
    const s32 neg_pi_bits = static_cast<s32>(0xC0490FDBu);
    const f32 two_pi      = 6.2831854820251465f;        // 0x40C90FDB

    u32 bits;
    std::memcpy(&bits, &angle, sizeof(bits));
    if (static_cast<s32>(bits) > pi_bits) {
        do {
            angle -= two_pi;
            std::memcpy(&bits, &angle, sizeof(bits));
        } while (static_cast<s32>(bits) > pi_bits);
    } else if (static_cast<s32>(bits) < neg_pi_bits) {
        do {
            angle += two_pi;
            std::memcpy(&bits, &angle, sizeof(bits));
        } while (static_cast<s32>(bits) > neg_pi_bits);
    }
    return angle;
}

/** Collect one entry into the four interleaved cursors built by
 *  0x002575A8: position (3 floats), colour (1 word), rotation (1 float) and
 *  scale (2 floats). */
void EmitEntry(const UiPartEntry& entry, UiBufferCursor& pos,
               UiBufferCursor& color, UiBufferCursor& rot,
               UiBufferCursor& scale_cursor, f32 scale_x, f32 scale_y,
               bool apply_entry_scale) {
    f32* p = reinterpret_cast<f32*>(pos.ptr);
    p[0] = entry.vector[0];
    p[1] = entry.vector[1];
    p[2] = entry.vector[2];
    Buffer_Advance(pos);

    *reinterpret_cast<u32*>(color.ptr) = entry.color;
    Buffer_Advance(color);

    *reinterpret_cast<f32*>(rot.ptr) = entry.rotation;
    Buffer_Advance(rot);

    f32 sx = entry.scale * scale_x;
    f32 sy = entry.scale * scale_y;
    if (apply_entry_scale) {
        sx *= entry.scale_x;
        sy *= entry.scale_y;
    }
    f32* s = reinterpret_cast<f32*>(scale_cursor.ptr);
    s[0] = sx;
    s[1] = sy;
    Buffer_Advance(scale_cursor);
}

/** Common tail of the 1/4/9 and 2 render paths (0x00268554..0x00268604 and
 *  0x00268E54..0x00268EE8). */
void FinishPartDraw(UiPartRenderContext* ctx, s32 visible, bool copy_back) {
    if (visible == 0) {
        return;
    }
    const u32 color = ByteSwap32(ctx->color);            // 0x0026855C..0x002685A8
    u8* sprite = static_cast<u8*>(ctx->sprite);
    u8* resource = *reinterpret_cast<u8**>(sprite + 0x0C);

    if (copy_back) {
        void* src = UiPart_EndScene(ctx->parts);        // 0x00219780
        if (src != nullptr) {
            u32 flags = *reinterpret_cast<u32*>(resource + 0xA8);
            *reinterpret_cast<u32*>(resource + 0xA8) = flags | 2;
            AsdMem_CopyFrom(src, resource + 0xAC, 8);   // 0x002bd610
        }
        *reinterpret_cast<u32*>(resource + 0x60) = static_cast<u32>(visible);
        *reinterpret_cast<u32*>(resource + 0x64) = color;
    } else {
        *reinterpret_cast<u32*>(resource + 0x64) = color;
        *reinterpret_cast<u32*>(resource + 0x60) = static_cast<u32>(visible);
    }

    u16 id = *reinterpret_cast<u16*>(ctx->parts->handle + 0x54);
    UiPart_PackUV(id);                                  // 0x0025741c
    UiPart_Submit(static_cast<u32>(reinterpret_cast<std::uintptr_t>(ctx->sprite)),
                  id);                                  // 0x00256c90
}

/** Prepare the four interleaved cursors for a part set. */
void AllocPartCursors(u32 handle, UiBufferCursor& pos, UiBufferCursor& color,
                      UiBufferCursor& rot, UiBufferCursor& scale_cursor) {
    UiPart_GetBufferAttrib(reinterpret_cast<void*>(handle), 1, &pos);
    UiPart_GetBufferAttrib(reinterpret_cast<void*>(handle), 2, &color);
    UiPart_GetBufferAttrib(reinterpret_cast<void*>(handle), 4, &scale_cursor);
    UiPart_GetBufferAttrib(reinterpret_cast<void*>(handle), 0x20, &rot);
}

} // namespace

// DECOMP_FUNC(0x00267fb0, 4672)
extern "C" u32 __h18_lift_00267fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00267fb0");
extern "C" u32 __h18_lift_00267fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r9 = r0;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    s[20] = s[0];
    sp = (sp) - (0x10cu);
    r8 = _cfg_rd32((r0 + 0x4cu));
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x3b808081u;
    r4 = (r0) & (0xffu);
    r12 = (r0 << 16u);
    r3 = (r0 >> 24u);
    r12 = (r12 >> 24u);
    s[4] = r3;
    r1 = (r0 << 8u);
    s[1] = r12;
    s[3] = r4;
    r1 = (r1 >> 24u);
    s[2] = r1;
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    r0 = 0x4ea91cu;
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[16] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[19] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
    r5 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r8 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00268604; }
    r0 = _cfg_rd16((r9 + 0xcu));
    r4 = _cfg_rd32((r8 + 0x18u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00268604; case 1u: goto L_00268070; case 2u: goto L_00268610; case 3u: goto L_00268604; case 4u: goto L_00268070; case 5u: goto L_00268eec; case 6u: goto L_00269050; case 7u: goto L_002691bc; case 8u: goto L_00268604; case 9u: goto L_00268070; default: break; } }
    goto L_00268604;
L_00268070:;
    r0 = (r9) + (0x54u);
    r1 = _cfg_rd32((r9 + 0x50u));
    r6 = 0x0u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x90u);
    r0 = _cfg_rd32((r8 + 0x20u));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[17] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_wr32((sp + 0x18u), r0);
    r11 = _cfg_rd32((r1 + 0xcu));
    r1 = 0x1u;
    r0 = r11;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r2 = (sp) + (0x100u);
    r1 = 0x2u;
    r0 = r11;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r2 = (sp) + (0x80u);
    r1 = 0x4u;
    r0 = r11;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r2 = (sp) + (0x88u);
    r1 = 0x20u;
    r0 = r11;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00268330; }
    r1 = (sp) + (0xe8u);
    r0 = r8;
    r0 = __h18_call_0024faa4(r0, r1, r2, r3);
    r1 = (sp) + (0x30u);
    r0 = r8;
    r0 = __h18_call_0024fa94(r0, r1, r2, r3);
    r10 = (sp) + (0xe8u);
    r7 = 0x4ea81cu;
    { u32 _b = r10;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r7) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r7) + (0x144u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r7 + 0x170u), r1);
    r1 = _cfg_rd32((sp + 0x34u));
    r3 = 0x0u;
    _cfg_wr32((r7 + 0x174u), r1);
    r1 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((r7 + 0x178u), r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((r7 + 0x17cu), r1);
    s[21] = _cfg_rd32((r7 + 0x140u));
    s[23] = _cfg_rd32((r7 + 0x14cu));
    s[31] = _cfg_rd32((r7 + 0x160u));
    s[30] = _cfg_rd32((r7 + 0x164u));
    { u32 _b = r0;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    }
    r0 = (r7) + (0x150u);
    { u32 _b = r0;
    s[26] = _cfg_rd32(_b + 0u);
    s[27] = _cfg_rd32(_b + 4u);
    s[28] = _cfg_rd32(_b + 8u);
    s[29] = _cfg_rd32(_b + 12u);
    }
    r0 = _cfg_rd32((r7 + 0x168u));
    _cfg_wr32((sp + 0x50u), r0);
    r0 = _cfg_rd32((r7 + 0x16cu));
    _cfg_wr32((sp + 0x54u), r0);
    r0 = _cfg_rd32((r7 + 0x170u));
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((r7 + 0x174u));
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = _cfg_rd32((r7 + 0x178u));
    _cfg_wr32((sp + 0x60u), r0);
    if (!Z && (N == V)) { r0 = 0x40490fdbu; }
    s[22] = _cfg_rd32((r7 + 0x17cu));
    if (!Z && (N == V)) { lr = (r0) | ((r0 << 30u)); }
    if (Z || (N != V)) { goto L_00268604; }
L_00268190:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00268544; }
    r1 = (sp) + (0x50u);
    r12 = 0x4ea81cu;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = (r12) + (0x168u);
    r7 = (r12) + (0x100u);
    _cfg_wr32((r12 + 0x140u), s[21]);
    _cfg_wr32((r12 + 0x14cu), s[23]);
    _cfg_wr32((r12 + 0x160u), s[31]);
    _cfg_wr32((r12 + 0x164u), s[30]);
    _cfg_wr32((r12 + 0x17cu), s[22]);
    r2 = r7;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    }
    r1 = (r12) + (0x144u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    }
    r1 = (r12) + (0x150u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[26]);
    _cfg_wr32(_b + 4u, s[27]);
    _cfg_wr32(_b + 8u, s[28]);
    _cfg_wr32(_b + 12u, s[29]);
    }
    r1 = (r12) + (0x140u);
    r12 = (r12) + (0x100u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[0] = _cfg_rd32((r7 + 0x4u));
    s[7] = _cfg_rd32((r1 + 0x10u));
    s[10] = _cfg_rd32((r1 + 0x14u));
    s[13] = _cfg_rd32((r1 + 0x18u));
    s[18] = _cfg_rd32((r1 + 0x1cu));
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[10]));
    s[13] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[13]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r7 = (r1) + (0x30u);
    s[19] = _cfg_rd32((r1 + 0x2cu));
    s[20] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[2] = _cfg_rd32(r2);
    s[8] = _cfg_rd32((r1 + 0x20u));
    s[9] = _cfg_rd32(r1);
    s[14] = _cfg_rd32((r1 + 0x28u));
    s[15] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[19])));
    { u32 _b = r7;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[8])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[1]) * _cfg_f32(s[14])));
    s[11] = _cfg_rd32((r1 + 0x24u));
    s[12] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[9])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[20])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[15])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[12])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    r7 = (sp) + (0x90u);
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    _cfg_wr32((r2 + 0xcu), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r1 = _cfg_rd32((sp + 0x90u));
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((sp + 0x90u));
    _cfg_wr32((r1 + 0x4u), s[1]);
    r1 = _cfg_rd32((sp + 0x90u));
    _cfg_wr32((r1 + 0x8u), s[2]);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x90u), r1);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((sp + 0x100u));
    r7 = _cfg_rev32(r2);
    r10 = _cfg_rev32(r2);
    r12 = _cfg_rev32(r2);
    r2 = _cfg_rev32(r2);
    r7 = (r7 >> 16u);
    r10 = (r10 >> 8u);
    r12 = (r12 >> 24u);
    _cfg_wr8(r1, r12);
    _cfg_wr8((r1 + 0x1u), r7);
    r7 = (sp) + (0x100u);
    _cfg_wr8((r1 + 0x2u), r10);
    _cfg_wr8((r1 + 0x3u), r2);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x100u), r1);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r1 = s[0];
    if (Z || (N != V)) { goto L_002684a8; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = 0x40c90fdbu; }
    if (Z || (N != V)) { goto L_002684cc; }
L_00268308:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00268308; }
    goto L_002684cc;
L_00268330:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00268604; }
    r0 = 0x40490fdbu;
    s[1] = 0x40c90fdbu;
    lr = (r0) | ((r0 << 30u));
L_00268348:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00268494; }
    r1 = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_rd32(r4);
    r7 = (sp) + (0x90u);
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((sp + 0x90u));
    r2 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r1 + 0x4u), r2);
    r1 = _cfg_rd32((sp + 0x90u));
    r2 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x90u), r1);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((sp + 0x100u));
    r12 = _cfg_rev32(r2);
    r7 = _cfg_rev32(r2);
    r10 = _cfg_rev32(r2);
    r12 = (r12 >> 24u);
    r7 = (r7 >> 16u);
    _cfg_wr8(r1, r12);
    _cfg_wr8((r1 + 0x1u), r7);
    r2 = _cfg_rev32(r2);
    r10 = (r10 >> 8u);
    r7 = (sp) + (0x100u);
    _cfg_wr8((r1 + 0x2u), r10);
    _cfg_wr8((r1 + 0x3u), r2);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x100u), r1);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r1 = s[0];
    if (Z || (N != V)) { goto L_002683fc; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026841c; }
L_002683e8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002683e8; }
    goto L_0026841c;
L_002683fc:;
    (void)_cfg_sub_f(r1, lr, N, Z, C, V);
    if (C && !Z) { r1 = s[0]; }
    if (C && !Z) { (void)_cfg_sub_f(r1, lr, N, Z, C, V); }
    if (!C || Z) { goto L_0026841c; }
L_0026840c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, lr, N, Z, C, V);
    if (C && !Z) { goto L_0026840c; }
L_0026841c:;
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r1 = _cfg_rd32((sp + 0x88u));
    r7 = (sp) + (0x88u);
    _cfg_wr32(r1, s[0]);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x88u), r1);
    s[0] = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((sp + 0x80u));
    s[2] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[2]);
    r1 = _cfg_rd32((sp + 0x80u));
    _cfg_wr32((r1 + 0x4u), s[0]);
    r1 = _cfg_rd32((r8 + 0xcu));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00268480; }
    s[3] = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32((sp + 0x80u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32(r1, s[2]);
    s[2] = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32((sp + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x4u), s[0]);
L_00268480:;
    r7 = (sp) + (0x80u);
    r6 = (r6) + (0x1u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x80u), r1);
L_00268494:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    r4 = (r4) + (0x28u);
    if (N != V) { goto L_00268348; }
    goto L_00268554;
L_002684a8:;
    (void)_cfg_sub_f(r1, lr, N, Z, C, V);
    if (C && !Z) { r1 = s[0]; }
    if (C && !Z) { (void)_cfg_sub_f(r1, lr, N, Z, C, V); }
    if (C && !Z) { s[1] = 0x40c90fdbu; }
    if (!C || Z) { goto L_002684cc; }
L_002684bc:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, lr, N, Z, C, V);
    if (C && !Z) { goto L_002684bc; }
L_002684cc:;
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r2 = _cfg_rd32((sp + 0x88u));
    r7 = (sp) + (0x88u);
    _cfg_wr32(r2, s[0]);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x88u), r1);
    s[0] = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((sp + 0x80u));
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[1]);
    r1 = _cfg_rd32((sp + 0x80u));
    _cfg_wr32((r1 + 0x4u), s[0]);
    r1 = _cfg_rd32((r8 + 0xcu));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00268530; }
    s[2] = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32((sp + 0x80u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32(r1, s[1]);
    s[1] = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32((sp + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[0]);
L_00268530:;
    r7 = (sp) + (0x80u);
    r6 = (r6) + (0x1u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x80u), r1);
L_00268544:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    r4 = (r4) + (0x28u);
    if (N != V) { goto L_00268190; }
L_00268554:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00268604; }
    r0 = _cfg_rd32((r9 + 0x4u));
    r12 = (r9) & ~(0xffu);
    r2 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r4 = _cfg_rev32(r0);
    r1 = (r2 >> 24u);
    r3 = (r3 >> 16u);
    r1 = (r1) | (r12);
    r3 = (r3 << 8u);
    r12 = (r3) & (0xff00u);
    r2 = (r4 >> 8u);
    r1 = (r1) & ~(0xff00u);
    r3 = (r2 << 16u);
    r2 = _cfg_rev32(r0);
    r1 = (r1) | (r12);
    r0 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r0 = (r0) | (r1);
    r0 = (r0) & ~(0xff000000u);
    r4 = (r0) | ((r2 << 24u));
    r0 = r8;
    r0 = __h18_call_00219780(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002685d8; }
    r1 = _cfg_rd32((r11 + 0xa8u));
    r2 = 0x8u;
    r1 = (r1) | (0x2u);
    _cfg_wr32((r11 + 0xa8u), r1);
    r1 = (r11) + (0xacu);
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
L_002685d8:;
    _cfg_wr32((r11 + 0x60u), r6);
    r11 = (r11 + 0x60u);
    _cfg_wr32((r11 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd32((r0 + 0x54u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0025741c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = _cfg_rd32((r0 + 0x54u));
    r0 = _cfg_rd32((r9 + 0x50u));
    r1 = ((r1) & 0xFFFFu);
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
L_00268604:;
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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
L_00268610:;
    r0 = _cfg_rd32((r9 + 0x50u));
    r7 = 0x0u;
    r2 = (sp) + (0x90u);
    r1 = 0x1u;
    r6 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x2cu), r6);
    r0 = _cfg_rd32((r9 + 0x44u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r8 + 0x20u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = r6;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = (sp) + (0x100u);
    r1 = 0x2u;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = (sp) + (0x80u);
    r1 = 0x4u;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = (sp) + (0x88u);
    r1 = 0x20u;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = (sp) + (0x20u);
    r1 = 0x80u;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r6 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x0u;
    r0 = __h18_call_001e18dc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0xb4u), r0);
    /* nop/hint */
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00268ab4; }
    r1 = (sp) + (0xe8u);
    r0 = r8;
    r0 = __h18_call_0024faa4(r0, r1, r2, r3);
    r1 = (sp) + (0x30u);
    r0 = r8;
    r0 = __h18_call_0024fa94(r0, r1, r2, r3);
    r6 = (sp) + (0xe8u);
    r10 = 0x4ea81cu;
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r10) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r10) + (0x140u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r10 + 0x170u), r1);
    r1 = _cfg_rd32((sp + 0x34u));
    r6 = 0x0u;
    _cfg_wr32((r10 + 0x174u), r1);
    r1 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((r10 + 0x178u), r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((r10 + 0x17cu), r1);
    s[28] = _cfg_rd32((r10 + 0x14cu));
    s[24] = _cfg_rd32((r10 + 0x150u));
    s[27] = _cfg_rd32((r10 + 0x154u));
    s[25] = _cfg_rd32((r10 + 0x158u));
    { u32 _b = r0;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r10 + 0x15cu));
    _cfg_wr32((sp + 0x48u), r0);
    r0 = _cfg_rd32((r10 + 0x164u));
    s[30] = _cfg_rd32((r10 + 0x160u));
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = _cfg_rd32((r10 + 0x16cu));
    s[29] = _cfg_rd32((r10 + 0x168u));
    _cfg_wr32((sp + 0x54u), r0);
    r0 = _cfg_rd32((r10 + 0x170u));
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((r10 + 0x174u));
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = _cfg_rd32((r10 + 0x178u));
    _cfg_wr32((sp + 0x60u), r0);
    s[26] = _cfg_rd32((r10 + 0x17cu));
    if (Z || (N != V)) { goto L_00268604; }
    r8 = 0x40490fdbu;
    s[31] = 0x40c90fdbu;
    s[16] = 0x3b808081u;
    s[17] = 0x437f0000u;
L_00268768:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00268e44; }
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_002571c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0xb0u);
    r0 = __h18_call_00256ffc(r0, r1, r2, r3);
    r0 = (sp) + (0x48u);
    r12 = 0x4ea81cu;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x54u);
    r3 = (r12) + (0x16cu);
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r0 = (r12) + (0x100u);
    r2 = r0;
    _cfg_wr32((r12 + 0x14cu), s[28]);
    _cfg_wr32((r12 + 0x150u), s[24]);
    _cfg_wr32((r12 + 0x154u), s[27]);
    _cfg_wr32((r12 + 0x158u), s[25]);
    _cfg_wr32((r12 + 0x15cu), s[0]);
    _cfg_wr32((r12 + 0x160u), s[30]);
    _cfg_wr32((r12 + 0x164u), s[1]);
    _cfg_wr32((r12 + 0x168u), s[29]);
    _cfg_wr32((r12 + 0x17cu), s[26]);
    r11 = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r3 = (r12) + (0x140u);
    r1 = (r12) + (0x140u);
    r10 = r2;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[21]);
    _cfg_wr32(_b + 4u, s[22]);
    _cfg_wr32(_b + 8u, s[23]);
    }
    lr = (r12) + (0x110u);
    r3 = (r12) + (0x110u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = (r12) + (0x150u);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[18] = _cfg_rd32((r12 + 0x15cu));
    s[9] = _cfg_rd32((r12 + 0x160u));
    s[11] = _cfg_rd32((r12 + 0x164u));
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[18]));
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = (r1) + (0x30u);
    s[12] = _cfg_rd32((r12 + 0x144u));
    s[15] = _cfg_rd32((r12 + 0x16cu));
    s[6] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[7]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[19] = _cfg_rd32((r1 + 0xcu));
    s[10] = _cfg_rd32((r12 + 0x140u));
    s[13] = _cfg_rd32((r12 + 0x168u));
    s[14] = _cfg_rd32((r12 + 0x148u));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[1]) * _cfg_f32(s[15])));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[9])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[9] = _cfg_rd32(r2);
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    r0 = (r12) + (0x100u);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[9]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[9]) * _cfg_f32(s[19])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[9]) * _cfg_f32(s[10])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[9]) * _cfg_f32(s[14])));
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[4]));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = _cfg_rd32((sp + 0x20u));
    s[3] = _cfg_rd32((sp + 0xc8u));
    { u32 _b = r11;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r11 = (sp) + (0x20u);
    _cfg_wr32(r1, s[3]);
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((sp + 0xccu));
    _cfg_wr32((r1 + 0x4u), r2);
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((sp + 0xd0u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((sp + 0xd4u));
    _cfg_wr32((r1 + 0xcu), r2);
    { u32 _b = r11;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r11 = (sp) + (0x90u);
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x20u), r1);
    r1 = _cfg_rd32((sp + 0x90u));
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((sp + 0x90u));
    _cfg_wr32((r1 + 0x4u), s[1]);
    r1 = _cfg_rd32((sp + 0x90u));
    _cfg_wr32((r1 + 0x8u), s[2]);
    { u32 _b = r11;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x90u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = (r1 << 8u);
    r2 = (r2 >> 24u);
    s[0] = r2;
    r2 = (r1 << 16u);
    r2 = (r2 >> 24u);
    s[1] = r2;
    r2 = (r1 >> 24u);
    s[2] = r2;
    r1 = (r1) & (0xffu);
    s[3] = r1;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r2 = (lr) + (0x4u);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    _cfg_wr32(lr, s[2]);
    _cfg_wr32((lr + 0xcu), s[3]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = _cfg_rd32((sp + 0xdcu));
    r12 = (r1 << 8u);
    r2 = (r1 << 16u);
    r12 = (r12 >> 24u);
    s[1] = r12;
    r2 = (r2 >> 24u);
    r12 = (r1 >> 24u);
    r1 = (r1) & (0xffu);
    s[3] = r2;
    s[2] = r1;
    s[0] = r12;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r1 = _cfg_rd32((sp + 0x6cu));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[1] = _cfg_rd32(r0);
    s[0] = _cfg_rd32(r3);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = _cfg_rd32((sp + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[17]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r2 = s[1];
    r1 = (r1 << 24u);
    r2 = (r2) & (0xffu);
    r1 = (r1) | ((r2 << 16u));
    r3 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    r3 = (r3) & (0xffu);
    r1 = (r1) | ((r3 << 8u));
    r12 = s[0];
    r12 = (r12) & (0xffu);
    r1 = (r1) | (r12);
    r12 = _cfg_rev32(r1);
    r2 = _cfg_rev32(r1);
    r3 = _cfg_rev32(r1);
    r12 = (r12 >> 24u);
    r2 = (r2 >> 16u);
    _cfg_wr8(r0, r12);
    _cfg_wr8((r0 + 0x1u), r2);
    r1 = _cfg_rev32(r1);
    r3 = (r3 >> 8u);
    r2 = (sp) + (0x100u);
    _cfg_wr8((r0 + 0x2u), r3);
    _cfg_wr8((r0 + 0x3u), r1);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x100u), r0);
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((sp + 0xc0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z || (N != V)) { goto L_00268dcc; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = s[31]; }
    if (Z || (N != V)) { goto L_00268df8; }
L_00268a94:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00268a94; }
    goto L_00268df8;
L_00268ab4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z || (N != V)) { goto L_00268604; }
    r8 = 0x40490fdbu;
    s[18] = 0x40c90fdbu;
    s[16] = 0x3b808081u;
    s[17] = 0x437f0000u;
L_00268ad0:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00268db8; }
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_002571c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0xb0u);
    r0 = __h18_call_00256ffc(r0, r1, r2, r3);
    r2 = 0x4ea81cu;
    r12 = _cfg_rd32((sp + 0x20u));
    r11 = _cfg_rd32((sp + 0xc8u));
    r10 = (r2) + (0x100u);
    _cfg_wr32((sp + 0x8u), r10);
    r3 = (r2) + (0x110u);
    r1 = (r2) + (0x110u);
    r0 = (r2) + (0x100u);
    lr = (r2) + (0x100u);
    _cfg_wr32(r12, r11);
    r2 = _cfg_rd32((sp + 0x20u));
    r12 = _cfg_rd32((sp + 0xccu));
    r10 = (sp) + (0x20u);
    _cfg_wr32((r2 + 0x4u), r12);
    r2 = _cfg_rd32((sp + 0x20u));
    r12 = _cfg_rd32((sp + 0xd0u));
    _cfg_wr32((r2 + 0x8u), r12);
    r2 = _cfg_rd32((sp + 0x20u));
    r12 = _cfg_rd32((sp + 0xd4u));
    _cfg_wr32((r2 + 0xcu), r12);
    { u32 _b = r10;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r10 = (sp) + (0x90u);
    r2 = (r2) + (r12);
    _cfg_wr32((sp + 0x20u), r2);
    r2 = _cfg_rd32((sp + 0x90u));
    r12 = _cfg_rd32(r4);
    _cfg_wr32(r2, r12);
    r2 = _cfg_rd32((sp + 0x90u));
    r12 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r12);
    r2 = _cfg_rd32((sp + 0x90u));
    r12 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r12);
    { u32 _b = r10;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (r12);
    _cfg_wr32((sp + 0x90u), r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r10 = (r2 << 8u);
    r11 = (r2 << 16u);
    r12 = (r2 >> 24u);
    r2 = (r2) & (0xffu);
    s[3] = r2;
    r10 = (r10 >> 24u);
    r11 = (r11 >> 24u);
    s[0] = r12;
    s[1] = r10;
    s[2] = r11;
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r2 = _cfg_rd32((sp + 0xdcu));
    r3 = (r2 << 8u);
    r10 = (r2 << 16u);
    r12 = (r3 >> 24u);
    r3 = (r2 >> 24u);
    s[0] = r3;
    s[3] = r12;
    r10 = (r10 >> 24u);
    r2 = (r2) & (0xffu);
    s[1] = r10;
    s[2] = r2;
    s[5] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    r10 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(r10, s[2]);
    _cfg_wr32((r10 + 0x4u), s[1]);
    _cfg_wr32((r10 + 0x8u), s[3]);
    _cfg_wr32((r10 + 0xcu), s[0]);
    s[0] = _cfg_rd32(r0);
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[2] = _cfg_rd32(lr);
    s[1] = _cfg_rd32((lr + 0x4u));
    s[0] = _cfg_rd32((lr + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[3] = _cfg_rd32((lr + 0xcu));
    r1 = _cfg_rd32((sp + 0x100u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[17]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[5]));
    r3 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    r0 = (r0 << 24u);
    r12 = (r3) & (0xffu);
    r0 = (r0) | ((r12 << 16u));
    r2 = s[1];
    r3 = (r2) & (0xffu);
    r2 = s[0];
    r0 = (r0) | ((r3 << 8u));
    r2 = (r2) & (0xffu);
    r0 = (r0) | (r2);
    r2 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r12 = _cfg_rev32(r0);
    r2 = (r2 >> 24u);
    _cfg_wr8(r1, r2);
    r3 = (r3 >> 16u);
    r0 = _cfg_rev32(r0);
    r12 = (r12 >> 8u);
    _cfg_wr8((r1 + 0x1u), r3);
    r2 = (sp) + (0x100u);
    _cfg_wr8((r1 + 0x2u), r12);
    _cfg_wr8((r1 + 0x3u), r0);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x100u), r0);
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((sp + 0xc0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z || (N != V)) { goto L_00268d44; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z || (N != V)) { goto L_00268d6c; }
L_00268d30:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00268d30; }
    goto L_00268d6c;
L_00268d44:;
    r0 = 0xc0490fdbu;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { r1 = s[0]; }
    if (C && !Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!C || Z) { goto L_00268d6c; }
L_00268d5c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00268d5c; }
L_00268d6c:;
    r0 = _cfg_rd32((sp + 0x88u));
    r7 = (r7) + (0x1u);
    _cfg_wr32(r0, s[0]);
    { u32 _a = (sp + 0x88u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x88u), r0);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((sp + 0xb8u));
    r0 = _cfg_rd32((sp + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((sp + 0xbcu));
    r0 = _cfg_rd32((sp + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    { u32 _a = (sp + 0x80u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x80u), r0);
L_00268db8:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0x28u);
    if (N != V) { goto L_00268ad0; }
    goto L_00268e54;
L_00268dcc:;
    r1 = 0xc0490fdbu;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r0 = s[0]; }
    if (C && !Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (C && !Z) { s[1] = s[31]; }
    if (!C || Z) { goto L_00268df8; }
L_00268de8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { goto L_00268de8; }
L_00268df8:;
    r1 = _cfg_rd32((sp + 0x88u));
    r7 = (r7) + (0x1u);
    _cfg_wr32(r1, s[0]);
    { u32 _a = (sp + 0x88u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x88u), r0);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((sp + 0xb8u));
    r0 = _cfg_rd32((sp + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((sp + 0xbcu));
    r0 = _cfg_rd32((sp + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    { u32 _a = (sp + 0x80u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x80u), r0);
L_00268e44:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0x28u);
    if (N != V) { goto L_00268768; }
L_00268e54:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00268604; }
    r0 = _cfg_rd32((r9 + 0x4u));
    r12 = (r9) & ~(0xffu);
    r2 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r4 = _cfg_rev32(r0);
    r1 = _cfg_rev32(r0);
    r0 = (r2 >> 24u);
    r2 = (r4 >> 16u);
    r0 = (r0) | (r12);
    r2 = (r2 << 8u);
    r3 = (r3 >> 8u);
    r2 = (r2) & (0xff00u);
    r0 = (r0) & ~(0xff00u);
    r0 = (r0) | (r2);
    r3 = (r3 << 16u);
    r2 = (r3) & (0xff0000u);
    r0 = (r0) & ~(0xff0000u);
    r0 = (r0) | (r2);
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
    r1 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r1 + 0x64u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r0 + 0x60u), r7);
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd32((r0 + 0x54u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0025741c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = _cfg_rd32((r0 + 0x54u));
    r0 = _cfg_rd32((r9 + 0x50u));
    r1 = ((r1) & 0xFFFFu);
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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
L_00268eec:;
    r6 = _cfg_rd32((r9 + 0x34u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z || (N != V)) { goto L_00268604; }
    r10 = 0x4ea81cu;
    s[20] = 0x3b808081u;
    s[21] = 0x437f0000u;
L_00268f08:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00269030; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r10) + (0x100u);
    r12 = (r10) + (0x110u);
    r9 = (r10) + (0x110u);
    r3 = (r0 << 8u);
    r8 = (r10) + (0x100u);
    r3 = (r3 >> 24u);
    s[0] = r3;
    r3 = (r0 << 16u);
    r2 = r1;
    r3 = (r3 >> 24u);
    s[2] = r3;
    r3 = (r0 >> 24u);
    s[3] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = r3;
    r0 = (r0) & (0xffu);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[3] = r0;
    r0 = (r1) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
    s[0] = _cfg_rd32(r8);
    s[1] = _cfg_rd32(r9);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r8, s[0]);
    s[0] = _cfg_rd32((r8 + 0x4u));
    s[1] = _cfg_rd32((r9 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x8u));
    s[1] = _cfg_rd32((r9 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r9 + 0xcu));
    s[0] = _cfg_rd32((r8 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r1 + 0xcu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    r1 = s[1];
    r0 = (r0 << 24u);
    r3 = (r1) & (0xffu);
    r0 = (r0) | ((r3 << 16u));
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r2 = (r2) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r1 = s[0];
    r1 = (r1) & (0xffu);
    r1 = (r1) | (r0);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_001e1900(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_0024c564(r0, r1, r2, r3);
L_00269030:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r4 = (r4) + (0x28u);
    r6 = (r6) + (0x4u);
    if (N != V) { goto L_00268f08; }
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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
L_00269050:;
    r6 = _cfg_rd32((r9 + 0x3cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z || (N != V)) { goto L_00268604; }
    r10 = 0x4ea81cu;
    s[20] = 0x3b808081u;
    s[21] = 0x437f0000u;
L_0026906c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026919c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r10) + (0x100u);
    r12 = (r10) + (0x110u);
    r9 = (r10) + (0x110u);
    r3 = (r0 << 8u);
    r8 = (r10) + (0x100u);
    r3 = (r3 >> 24u);
    s[0] = r3;
    r3 = (r0 << 16u);
    r2 = r1;
    r3 = (r3 >> 24u);
    s[3] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = r3;
    r3 = (r0 >> 24u);
    s[1] = r3;
    r0 = (r0) & (0xffu);
    s[4] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[2] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(static_cast<float>(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_wr32(r1, s[2]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[3]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
    s[0] = _cfg_rd32(r8);
    s[1] = _cfg_rd32(r9);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r8, s[0]);
    s[0] = _cfg_rd32((r8 + 0x4u));
    s[1] = _cfg_rd32((r9 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x8u));
    s[1] = _cfg_rd32((r9 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r9 + 0xcu));
    s[0] = _cfg_rd32((r8 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0xcu), s[0]);
    s[3] = _cfg_rd32(r2);
    s[0] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[2] = _cfg_rd32((r1 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r1 = s[1];
    r2 = (r2 << 24u);
    r3 = (r1) & (0xffu);
    r2 = (r2) | ((r3 << 16u));
    r0 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = (r0) & (0xffu);
    r0 = s[0];
    r3 = (r0) & (0xffu);
    r0 = (r2) | ((r1 << 8u));
    r1 = (r3) | (r0);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002a37dc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_00281adc(r0, r1, r2, r3);
L_0026919c:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r4 = (r4) + (0x28u);
    r6 = (r6) + (0x4u);
    if (N != V) { goto L_0026906c; }
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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
L_002691bc:;
    r0 = _cfg_rd32((r8 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x54u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0025741c(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_002c7cc4(r0, r1, r2, r3);
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void ui_func_00267fb0(UiPartRenderContext* ctx, f32 scale) {
    UiPartSet* parts = ctx->parts;                       // 0x00267FC4

    // Input colour -> float quad.  The store lands at 0x004EA81C + 0x100,
    // which is exactly 0x004EA91C (`vstmia r0,{s16,s17,s18,s19}`, 0x0026801C).
    f32 tint[4];
    UnpackColor(ctx->color, tint);
    for (s32 i = 0; i < 4; ++i) {
        g_UiPartRenderState.vector[i] = tint[i];
    }

    if (parts->count == 0 || parts->field_10 == 0) {     // 0x00268020..0x00268030
        return;
    }

    switch (ctx->kind) {                                 // 0x00268034..0x00268040
    case 0:
    case 3:
    case 8:
        return;
    case 1:
    case 4:
    case 9: {
        // 0x00268070
        s32 visible = 0;
        f32 scale_x = ctx->scale_x * scale;              // 0x00268088
        f32 scale_y = ctx->scale_y * scale;              // 0x0026808C
        u8* resource = *reinterpret_cast<u8**>(
            static_cast<u8*>(ctx->sprite) + 0x0C);   // `ldr fp,[r1,#0xc]`
        UiBufferCursor pos, color, rot, scale_cursor;
        AllocPartCursors(static_cast<u32>(reinterpret_cast<std::uintptr_t>(
                             resource)), pos, color, rot, scale_cursor);

        if ((parts->flags & 1) == 0) {                   // 0x002680D4..0x002680DC
            // Direct screen-space path (0x00268330).
            for (s32 i = 0; i < parts->count; ++i) {
                UiPartEntry& entry = parts->entries[i];
                if (entry.index < 0) {                   // 0x00268348..0x00268350
                    continue;
                }
                f32* p = reinterpret_cast<f32*>(pos.ptr);
                p[0] = entry.vector[0];
                p[1] = entry.vector[1];
                p[2] = entry.vector[2];
                Buffer_Advance(pos);

                *reinterpret_cast<u32*>(color.ptr) = entry.color;
                Buffer_Advance(color);

                entry.rotation = NormalizeAngle(entry.rotation);
                *reinterpret_cast<f32*>(rot.ptr) = entry.rotation;
                Buffer_Advance(rot);

                f32 sx = entry.scale * scale_x;
                f32 sy = entry.scale * scale_y;
                if ((parts->flags & 2) != 0) {           // 0x00268454..0x0026845C
                    sx *= entry.scale_x;
                    sy *= entry.scale_y;
                }
                f32* s = reinterpret_cast<f32*>(scale_cursor.ptr);
                s[0] = sx;
                s[1] = sy;
                Buffer_Advance(scale_cursor);
                ++visible;                               // 0x00268484
            }
            FinishPartDraw(ctx, visible, true);          // 0x00268554
            return;
        }

        // Matrix path (0x002680E0).
        f32 part_vector[4];
        f32 part_matrix[16];
        UiPart_GetVector(parts, part_vector);            // 0x0024faa4
        UiPart_GetMatrix(parts, part_matrix);            // 0x0024fa94
        for (s32 i = 0; i < 4; ++i) {
            g_UiPartRenderState.vector[i] = part_vector[i];
        }
        UiPart_GetSceneMatrix(g_UiPartRenderState.matrix); // 0x002a2f1c
        for (s32 i = 0; i < 4; ++i) {
            g_UiPartRenderState.matrix[12 + i] = part_matrix[i];
        }

        // Save the 16 scene-matrix words (0x0026813C..0x00268188).
        f32 saved_matrix[16];
        std::memcpy(saved_matrix, g_UiPartRenderState.matrix,
                    sizeof(saved_matrix));

        if (parts->count <= 0) {                         // 0x0026818C
            return;
        }

        for (s32 i = 0; i < parts->count; ++i) {
            UiPartEntry& entry = parts->entries[i];
            if (entry.index < 0) {                       // 0x00268190..0x00268198
                continue;
            }
            std::memcpy(g_UiPartRenderState.matrix, saved_matrix,
                        sizeof(saved_matrix));           // 0x002681A8..0x002681D8
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.vector[j] = entry.vector[j];
            }

            f32 transformed[4];
            TransformVector(g_UiPartRenderState.matrix,
                            g_UiPartRenderState.vector, transformed);
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.vector[j] = transformed[j];
            }

            // Position (3 floats) and colour (a byte-swapped round trip that
            // is exactly the original ARGB word: 0x002682A4..0x002682E4).
            f32* p = reinterpret_cast<f32*>(pos.ptr);
            p[0] = g_UiPartRenderState.vector[0];
            p[1] = g_UiPartRenderState.vector[1];
            p[2] = g_UiPartRenderState.vector[2];
            Buffer_Advance(pos);

            *reinterpret_cast<u32*>(color.ptr) = entry.color;
            Buffer_Advance(color);

            entry.rotation = NormalizeAngle(entry.rotation);
            *reinterpret_cast<f32*>(rot.ptr) = entry.rotation;
            Buffer_Advance(rot);

            f32 sx = entry.scale * scale_x;
            f32 sy = entry.scale * scale_y;
            if ((parts->flags & 2) != 0) {               // 0x00268454
                sx *= entry.scale_x;
                sy *= entry.scale_y;
            }
            f32* s = reinterpret_cast<f32*>(scale_cursor.ptr);
            s[0] = sx;
            s[1] = sy;
            Buffer_Advance(scale_cursor);
            ++visible;                                   // 0x00268484
        }

        FinishPartDraw(ctx, visible, true);              // 0x00268554
        return;
    }

    case 2: {
        // 0x00268610
        u8* sprite = static_cast<u8*>(ctx->sprite);
        u8* resource = *reinterpret_cast<u8**>(sprite + 0x0C); // [sp+0x2c]
        void* texture = ctx->field_44;                  // [sp+0xc]
        s32 visible = 0;
        UiBufferCursor pos, color, rot, scale_cursor, extra_cursor;
        AllocPartCursors(static_cast<u32>(reinterpret_cast<std::uintptr_t>(
                             resource)), pos, color, rot, scale_cursor);
        UiPart_GetBufferAttrib(resource, 0x80, &extra_cursor); // 0x00268670

        void* texture_object = UiPart_SetupTexture(texture, 0); // 0x001e18dc
        *reinterpret_cast<u32*>(resource + 0xB4) =
            static_cast<u32>(reinterpret_cast<std::uintptr_t>(texture_object));
        UiPart_FlushTexture(texture_object);             // 0x00269758

        if ((parts->flags & 1) == 0) {                   // 0x0026869C
            // Direct path (0x00268AB4).
            if (parts->count <= 0) {
                return;
            }
            for (s32 i = 0; i < parts->count; ++i) {
                UiPartEntry& entry = parts->entries[i];
                if (entry.index < 0) {
                    continue;
                }
                f32 params[10] = {};
                UiPart_SetupParams(texture);             // 0x002571c8
                UiPart_GetParams(texture, params);       // 0x00256ffc

                f32* p = reinterpret_cast<f32*>(pos.ptr);
                p[0] = entry.vector[0];
                p[1] = entry.vector[1];
                p[2] = entry.vector[2];
                Buffer_Advance(pos);
                f32* e = reinterpret_cast<f32*>(extra_cursor.ptr);
                e[0] = params[6];
                e[1] = params[7];
                e[2] = params[8];
                e[3] = params[9];
                Buffer_Advance(extra_cursor);

                // Colour quad (0x00268B80..0x00268C2C).
                f32 c[4];
                UnpackColor(entry.color, c);
                for (s32 j = 0; j < 4; ++j) {
                    g_UiPartRenderState.color[j] =
                        c[j] * tint[j];
                }
                *reinterpret_cast<u32*>(color.ptr) =
                    PackColor(g_UiPartRenderState.color);
                Buffer_Advance(color);

                f32 angle = entry.rotation + params[4];  // [sp+0xc0]
                angle = NormalizeAngle(angle);
                *reinterpret_cast<f32*>(rot.ptr) = angle;
                Buffer_Advance(rot);

                f32 sx = entry.scale * scale;            // 0x00268D84
                f32 sy = entry.scale * scale;
                f32* s = reinterpret_cast<f32*>(scale_cursor.ptr);
                s[0] = sx;
                s[1] = sy;
                Buffer_Advance(scale_cursor);
                ++visible;                               // 0x00268D70
            }
            // Tail (0x00268E54) stores the count and colour on the resource.
            if (visible != 0) {
                *reinterpret_cast<u32*>(resource + 0x64) =
                    ByteSwap32(ctx->color);              // 0x00268E5C..0x00268EA8
                *reinterpret_cast<u32*>(resource + 0x60) =
                    static_cast<u32>(visible);
                u16 id = *reinterpret_cast<u16*>(ctx->parts->handle + 0x54);
                UiPart_PackUV(id);
                UiPart_Submit(static_cast<u32>(
                                  reinterpret_cast<std::uintptr_t>(ctx->sprite)),
                              id);
            }
            return;
        }

        // Matrix path (0x002686A8..0x00268A68).
        f32 part_vector[4];
        f32 part_matrix[16];
        UiPart_GetVector(parts, part_vector);            // 0x0024faa4
        UiPart_GetMatrix(parts, part_matrix);            // 0x0024fa94
        for (s32 i = 0; i < 4; ++i) {
            g_UiPartRenderState.vector[i] = part_vector[i];
        }
        UiPart_GetSceneMatrix(g_UiPartRenderState.matrix); // 0x002a2f1c
        for (s32 i = 0; i < 4; ++i) {
            g_UiPartRenderState.matrix[12 + i] = part_matrix[i];
        }
        f32 saved_matrix[16];
        std::memcpy(saved_matrix, g_UiPartRenderState.matrix,
                    sizeof(saved_matrix));

        if (parts->count <= 0) {
            return;
        }
        for (s32 i = 0; i < parts->count; ++i) {
            UiPartEntry& entry = parts->entries[i];
            if (entry.index < 0) {
                continue;
            }
            std::memcpy(g_UiPartRenderState.matrix, saved_matrix,
                        sizeof(saved_matrix));
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.vector[j] = entry.vector[j];
            }
            f32 params[10] = {};
            UiPart_SetupParams(texture);                 // 0x002571c8
            UiPart_GetParams(texture, params);           // 0x00256ffc
            f32 transformed[4];
            TransformVector(g_UiPartRenderState.matrix,
                            g_UiPartRenderState.vector, transformed);
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.vector[j] = transformed[j];
            }

            // Position + extra 4 floats (0x00268880..0x002688E8).
            f32* p = reinterpret_cast<f32*>(pos.ptr);
            p[0] = g_UiPartRenderState.vector[0];
            p[1] = g_UiPartRenderState.vector[1];
            p[2] = g_UiPartRenderState.vector[2];
            Buffer_Advance(pos);
            f32* e = reinterpret_cast<f32*>(extra_cursor.ptr);
            e[0] = params[6];
            e[1] = params[7];
            e[2] = params[8];
            e[3] = params[9];
            Buffer_Advance(extra_cursor);

            f32 c[4];
            UnpackColor(entry.color, c);
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.color[j] = c[j] * tint[j];
            }
            *reinterpret_cast<u32*>(color.ptr) =
                PackColor(g_UiPartRenderState.color);
            Buffer_Advance(color);

            f32 angle = entry.rotation + params[4];      // [sp+0xc0]
            angle = NormalizeAngle(angle);
            *reinterpret_cast<f32*>(rot.ptr) = angle;
            Buffer_Advance(rot);

            f32 sx = entry.scale * scale;                // 0x00268E1C
            f32 sy = entry.scale * scale;
            f32* s = reinterpret_cast<f32*>(scale_cursor.ptr);
            s[0] = sx;
            s[1] = sy;
            Buffer_Advance(scale_cursor);
            ++visible;                                   // 0x00268DFC
        }
        if (visible == 0) {
            return;
        }
        *reinterpret_cast<u32*>(resource + 0x64) =
            ByteSwap32(ctx->color);                      // 0x00268E5C..0x00268EA8
        *reinterpret_cast<u32*>(resource + 0x60) = static_cast<u32>(visible);
        u16 id = *reinterpret_cast<u16*>(ctx->parts->handle + 0x54);
        UiPart_PackUV(id);
        UiPart_Submit(static_cast<u32>(
                          reinterpret_cast<std::uintptr_t>(ctx->sprite)), id);
        return;
    }

    case 5: {
        // 0x00268EEC: blit each part through the +0x34 handle array.
        u32* handles = ctx->handles_34;
        for (s32 i = 0; i < parts->count; ++i) {
            UiPartEntry& entry = parts->entries[i];
            if (entry.index < 0) {                       // 0x00268F08..0x00268F10
                continue;
            }
            f32 c[4];
            UnpackColor(entry.color, c);                 // 0x00268F14..0x00268F74
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.vector[j] = c[j];
                g_UiPartRenderState.color[j] = tint[j];
            }
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.vector[j] *=
                    g_UiPartRenderState.color[j];        // 0x00268F88..0x00268FC4
            }
            u32 packed = PackColor(g_UiPartRenderState.vector);
            UiPart_SubmitA(handles[i], packed);          // 0x001e1900
            UiPart_SubmitB(handles[i]);                  // 0x0024c564
        }
        return;
    }

    case 6: {
        // 0x00269050: same loop through the +0x3C handle array.
        u32* handles = ctx->handles_3c;
        for (s32 i = 0; i < parts->count; ++i) {
            UiPartEntry& entry = parts->entries[i];
            if (entry.index < 0) {
                continue;
            }
            f32 c[4];
            UnpackColor(entry.color, c);
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.color[j] = c[j];
            }
            for (s32 j = 0; j < 4; ++j) {
                g_UiPartRenderState.color[j] *= tint[j];
            }
            u32 packed = PackColor(g_UiPartRenderState.color);
            UiPart_SubmitC(handles[i], packed);          // 0x002a37dc
            UiPart_SubmitD(handles[i]);                  // 0x00281adc
        }
        return;
    }

    case 7: {
        // 0x002691BC: direct model draw.
        u16 id = *reinterpret_cast<u16*>(parts->handle + 0x54);
        UiPart_PackUV(id);                               // 0x0025741c
        UiPart_DrawDirect(ctx);                          // 0x002c7cc4
        return;
    }

    default:
        return;
    }
}
#endif

// ---------------------------------------------------------------------------
// 0x00197D2C: quest list / detail screen
// ---------------------------------------------------------------------------

namespace {

/** Quest row fields read by 0x00197D2C. */
struct QuestRuntimeRow {
    u8  pad_000[0x150];
    u32 objective_count;            // +0x150: `ldr r1,[r7,#0x150]` (0x00197FD8)
    u16 primary_state;              // +0x154: `ldrh r0,[r5]` (0x00198140)
    u16 primary_target;             // +0x156: `ldrh r0,[r5,#2]` (0x00198200)
    u16 primary_reward;             // +0x158: `ldrh r1,[r5,#4]` (0x001982F8)
};
static_assert(offsetof(QuestRuntimeRow, objective_count) == 0x150);
static_assert(offsetof(QuestRuntimeRow, primary_state) == 0x154);
static_assert(offsetof(QuestRuntimeRow, primary_target) == 0x156);
static_assert(offsetof(QuestRuntimeRow, primary_reward) == 0x158);

/** 0x20-byte reward entry returned by 0x002990DC. */
struct QuestRewardEntry {
    u16 field_00;
    u16 field_02;
    u16 item_id;                    // +0x04: `ldrh r0,[sp,#0xc]` (0x00198A20)
    u8  has_name;                   // +0x06: `ldrb r0,[sp,#0xe]` (0x00198A18)
    u8  pad_07;
    u32 field_08;                   // +0x08: `ldr r1,[sp,#0x10]` (0x001989F8)
    u8  pad_0c[0x14];
};
static_assert(offsetof(QuestRewardEntry, item_id) == 0x04);
static_assert(offsetof(QuestRewardEntry, has_name) == 0x06);
static_assert(offsetof(QuestRewardEntry, field_08) == 0x08);
static_assert(sizeof(QuestRewardEntry) == 0x20);

constexpr const char* kQuestSeparator = "\x81\x7C \x81\x7C \x81\x7C";
constexpr const char* kQuestDash      = "\x81\x7C\x81\x7C\x81\x7C";
constexpr const char* kQuestNoData    = "\x83\x66\x81\x5B\x83\x5E\x96\xB3\x82\xB5x%d";
constexpr const char* kQuestMacca     = "%s\x81\x40\x82\x6D\x82\x8F\x82\x8E\x82\x85";
constexpr const char* kQuestRewardFmt = "%s\x81\x40%s\x81\x5F%s";

} // namespace

// DECOMP_FUNC(0x00197d2c, 4432)
extern "C" u32 __h18_lift_00197d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00197d2c");
extern "C" u32 __h18_lift_00197d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[456];
    _cfg_zero_sp(sp_buf, 456u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 456));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x144u);
    r0 = 0x43dd50u;
    s[20] = 0x3ea66666u;
    r10 = 0x44ea00u;
    s[0] = s[20];
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x500u);
    _cfg_wr32((sp + 0xf8u), r0);
    r0 = _cfg_rd8((r4 + 0x5c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r4) + (0x400u); }
    if (!Z) { r5 = (r4) + (0x400u); }
    if (!Z) { r7 = (r7) + (0x1fcu); }
    if (!Z) { r5 = (r5) + (0x2c4u); }
    if (Z) { r7 = (r4) + (0x660u); }
    if (Z) { r5 = (r4) + (0x700u); }
    if (Z) { r5 = (r5) + (0x8au); }
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xf8u));
    r0 = (r0) + (r8);
    r0 = (r5) + ((r0 << 1u));
    r1 = _cfg_rd8((r1 + 0xf2u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x98u), r0);
    if (Z) { goto L_00197dd8; }
    r0 = 0x97eu;
    r0 = _cfg_rd16((r0 + r4));
    _cfg_wr32((sp + 0x98u), r0);
L_00197dd8:;
    s[21] = 0x3ea3d70au;
    r0 = _cfg_rd32(r10);
    s[0] = s[21];
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd32((r4 + 0x4u));
    r5 = r9;
    r0 = r6;
    (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x19u, N, Z, C, V); }
    r7 = s[0];
    if (!Z) { goto L_00197e2c; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x94u);
    r8 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r5 = (r0) + (r9);
    r0 = r8;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_00197e2c:;
    r8 = 0x65u;
    r2 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = (r5) + (r7);
    r1 = 0x29u;
    r0 = r2;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[19] = 0x3ea147aeu;
    r5 = 0x44ea00u;
    s[0] = s[19];
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = 0x1u;
    r1 = 0x29u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = s[0];
    r3 = (r9) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[18] = 0x3e9eb852u;
    r0 = _cfg_rd32(r5);
    s[0] = s[18];
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = 0x0u;
    r1 = 0x29u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = s[0];
    r3 = (r9) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    s[17] = 0x0u;
    s[16] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001984b8; }
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    s[0] = s[18];
    r10 = (r5) + (0x0u);
    r7 = r0;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((sp + 0x98u));
    r5 = s[0];
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x68u;
    r3 = (r9) + (r5);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r6);
    if (Z) { goto L_00197f1c; }
    r2 = 0x10u;
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00197f2c;
L_00197f1c:;
    r2 = 0xfu;
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00197f2c:;
    r1 = 0x11u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r8 = (r9) + (r5);
    r1 = (r1) + (r8);
    r2 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x98u));
    r3 = 0x6au;
    r0 = __h18_call_0029af60(r0, r1, r2, r3);
    r1 = 0x12u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x98u));
    r1 = 0x0u;
    r0 = __h18_call_002bcfcc(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x197f80u) + (0x180u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r5 + 0xau));
    s[18] = 0x3ee66666u;
    r0 = (r0) + (r8);
    r1 = (r1) + (r6);
    s[0] = r0;
    s[1] = r1;
    s[4] = s[16];
    s[3] = s[17];
    s[2] = s[18];
    r2 = (sp) + (0x18u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = (~(0x0u));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    s[0] = 0x3e9c28f6u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd32((r7 + 0x150u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = s[0];
    if (!C || Z) { goto L_00198044; }
    r11 = 0x5u;
    r10 = 0x6au;
    r8 = (r9) + (r0);
L_00197ff8:;
    r0 = (r5) + ((r5 >> 31u));
    r1 = (r11) + (_cfg_asr32(r0, 1u));
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    _cfg_logic_f((r5) & (0x1u), N, Z);
    r1 = (r1) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = (r0) + (r8);
    if (Z) { goto L_001981e4; }
    r2 = 0xeu;
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00198034:;
    r0 = _cfg_rd32((r7 + 0x150u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00197ff8; }
L_00198044:;
    r11 = 0x44ea00u;
    s[0] = s[19];
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x1au;
    r0 = 0x29u;
    r10 = s[0];
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_0011b374(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x198080u) + (0x80u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r8 = (r9) + (r10);
    r0 = (r0) + (r8);
    r1 = (r1) + (r6);
    s[0] = r0;
    s[1] = r1;
    s[4] = s[16];
    s[3] = s[17];
    s[2] = s[18];
    r2 = (sp) + (0x18u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = 0xffu;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019810c;
L_0019810c:;
    r1 = _cfg_rd32((sp + 0x98u));
    r0 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd8((r0 + 0x200u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r1 = (r0 << 28u);
    r1 = (r1 >> 31u);
    r1 = (r1) + ((r1 << 1u));
    r1 = (r7) + ((r1 << 2u));
    r5 = (r1) + (0x154u);
    if (Z) { goto L_00198140; }
    r0 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r7) + (0x154u); }
L_00198140:;
    r0 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00198200; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0019837c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001983b0; }
    r1 = (0x198164u) + (0x39cu);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1bu;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
L_00198174:;
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    s[4] = s[16];
    r0 = (r1) + (r8);
    r1 = (r2) + (r6);
    s[0] = r0;
    s[1] = r1;
    s[3] = s[17];
    s[2] = s[18];
    r2 = (sp) + (0x18u);
    r1 = (~(0x0u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001981b0:;
    s[0] = s[21];
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = r6;
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V); }
    r7 = s[0];
    r8 = (r9) + (r7);
    if (Z) { goto L_001983e0; }
    goto L_00198410;
L_001981e4:;
    r2 = 0xdu;
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198034;
L_00198200:;
    r0 = _cfg_rd16((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198354; }
    r1 = 0x1bu;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r5 + 0x2u));
    r1 = (r1) + (r8);
    r2 = (r2) + (r6);
    r3 = 0x6au;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r1 = 0x1cu;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r5 + 0x2u));
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x198264u) - (0x164u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0xau));
    s[4] = s[16];
    r0 = (r0) + (r8);
    r1 = (r1) + (r6);
    s[0] = r0;
    s[1] = r1;
    s[3] = s[17];
    s[2] = s[18];
    r2 = (sp) + (0x18u);
    r1 = (~(0x0u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    s[0] = s[17];
    r1 = 0x2u;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[1] = 0x40400000u;
    r3 = (0x1982c0u) + (0x24cu);
    r2 = 0x6au;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = 0x7u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = 0x0u;
    r2 = _cfg_rd16s((r7 + 0x8u));
    r0 = _cfg_rd16s((r7 + 0xau));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    r8 = (r1) + (r10);
    r1 = (r2) + (r9);
    r2 = (r0) + (r6);
    r1 = (r1) + (r8);
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x4u));
    r0 = (sp) + (0xb0u);
    r0 = __h18_call_00290a68(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = _cfg_rd16s((r7 + 0xau));
    s[4] = s[16];
    r1 = (r1) + (r9);
    r1 = (r1) + (r8);
    r0 = (r0) + (r6);
    r1 = (r1) + (0x7u);
    s[1] = r0;
    s[0] = r1;
    s[3] = s[17];
    s[2] = s[18];
    r2 = (sp) + (0xb0u);
    r1 = (~(0x0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001981b0;
L_00198354:;
    r2 = _cfg_rd16((r5 + 0x4u));
    r1 = (0x198360u) + (0x1b0u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1cu;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001981b0;
L_0019837c:;
    r1 = _cfg_rd16((r5 + 0x4u));
    r0 = (sp) + (0xb0u);
    r0 = __h18_call_00290a68(r0, r1, r2, r3);
    r2 = (sp) + (0xb0u);
    r1 = (0x198394u) + (0x18cu);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1bu;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198174;
L_001983b0:;
    r0 = _cfg_rd16((r5 + 0x2u));
    r0 = __h18_call_00333be8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1983c4u) - (0x2c4u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1bu;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198174;
L_001983e0:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x94u);
    r5 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r0 = (r0) + (r9);
    r8 = (r0) + (r7);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r5 = (r0) + (r6);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { goto L_0019857c; }
L_00198410:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { goto L_0019857c; }
    r0 = 0x6au;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x23u;
    r1 = 0x29u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0019843c:;
    r1 = 0x25u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = 0x6u;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r10);
    r1 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    s[0] = s[16];
    r2 = (r1) + (r5);
    r7 = (r4) + (0x400u);
    r1 = (r3) + (r8);
    r0 = _cfg_rd32((r4 + 0x5d8u));
    r7 = (r7) + (0x1d8u);
    r3 = 0x6fu;
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
    r1 = 0x26u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r10);
    r1 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    s[0] = s[16];
    r2 = (r1) + (r5);
    r1 = (r3) + (r8);
    r0 = _cfg_rd32(r7);
    r3 = 0x6fu;
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
L_001984b8:;
    r0 = 0x44ea00u;
    s[0] = s[20];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r4) + (0x1d8u);
    r10 = s[0];
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r0 = (r0) + (r9);
    r8 = (r0) + (r10);
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = (r0) + (r6);
    r0 = 0x65u;
    r3 = r8;
    r2 = 0x3u;
    r1 = 0x29u;
    goto L_00198530;
L_00198530:;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198e30; }
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0xf8u));
    r0 = _cfg_rd8((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019867c; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198784; }
    goto L_00198764;
L_0019857c:;
    r0 = (r4) + (0x520u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r7 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001985dc; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_001985dc:;
    r0 = 0x68u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x60u;
    r1 = 0x29u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r7 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00198648; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_00198648:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x6au;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x24u;
    r1 = 0x29u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019843c;
L_0019867c:;
    r0 = _cfg_rd8((r11 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x98u));
    if (Z) { goto L_001986a0; }
    r0 = __h18_call_0028f5a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001986cc; }
    goto L_001986b8;
L_001986a0:;
    /* nop/hint */
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00198764; }
    goto L_00198784;
L_001986b8:;
    /* nop/hint */
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198750; }
L_001986cc:;
    /* nop/hint */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x98u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00198738; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_0019871c; }
    r0 = 0x68u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x2au;
    r1 = 0x29u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198784;
L_0019871c:;
    s[0] = r10;
    r0 = (r4) + (0x264u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198784;
L_00198738:;
    /* nop/hint */
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198784; }
    goto L_00198764;
L_00198750:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198784; }
L_00198764:;
    r0 = 0x68u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x2bu;
    r1 = 0x29u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00198784:;
    r0 = _cfg_rd32((r4 + 0x5d0u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r9) + (r10); }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0xcu), r0); }
    if (Z || (N != V)) { goto L_00198810; }
L_0019879c:;
    r0 = _cfg_rd32((r4 + 0x5c8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_00198800; }
    r1 = (r5) + (0x48u);
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x65u;
    r2 = 0x40u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r10 + 0x8u));
    r1 = _cfg_rd32((sp + 0xcu));
    r3 = (r0) + (r1);
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198828; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00198860; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_001988a4; }
L_00198800:;
    r0 = _cfg_rd32((r4 + 0x5d0u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0019879c; }
L_00198810:;
    r0 = _cfg_rd32((r4 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r10 = 0x6u; }
    if (Z) { goto L_001988dc; }
    goto L_001989a0;
L_00198828:;
    r0 = _cfg_rd16s((r10 + 0xau));
    r1 = 0x6au;
    r2 = 0x41u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r10 + 0x8u));
    r1 = _cfg_rd32((sp + 0xcu));
    r3 = (r0) + (r1);
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198800;
L_00198860:;
    r0 = _cfg_rd8((r11 + 0x7u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_001988a4; }
    r0 = _cfg_rd16s((r10 + 0xau));
    r1 = 0x6au;
    r2 = 0x42u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r10 + 0x8u));
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = (r1) + (r0);
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198800;
L_001988a4:;
    r0 = _cfg_rd16s((r10 + 0xau));
    r1 = 0x6au;
    r2 = 0x43u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r10 + 0x8u));
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = (r1) + (r0);
    r1 = 0x29u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198800;
L_001988dc:;
    r1 = 0x34u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r5) + ((r5 << 4u));
    r1 = (r1) + (r7);
    r2 = (r2) + (r1);
    s[0] = s[16];
    r1 = (r3) + (r8);
    r0 = _cfg_rd32((r4 + 0x5d4u));
    r3 = 0x6fu;
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001988dc; }
    r0 = 0x44ea00u;
    s[0] = s[21];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x48u;
    r0 = 0x29u;
    r10 = s[0];
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x6fu;
    r10 = (r10) + (r9);
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x44u;
    r1 = 0x29u;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0x74u;
    r2 = 0x45u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x29u;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001989a0:;
    r0 = _cfg_rd32((r4 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00198c9c; }
    r0 = _cfg_rd8((r11 + 0x7u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_00198cdc; }
    r0 = 0x1u;
    r10 = 0x0u;
    s[18] = 0x3f147ae1u;
    r5 = r10;
    _cfg_wr32((sp + 0x138u), r0);
L_001989cc:;
    r0 = _cfg_rd32((sp + 0x98u));
    r2 = (sp) + (0x8u);
    r1 = r5;
    r0 = __h18_call_002990dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198ae0; }
    r1 = 0x34u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xf0u), r0);
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = (sp) + (0x118u);
    r0 = __h18_call_00290a68(r0, r1, r2, r3);
    r0 = (r11) + ((r5 << 3u));
    _cfg_wr32((sp + 0x14u), r0);
    r1 = _cfg_rd32((r0 + 0x170u));
    r0 = (sp) + (0xf8u);
    r0 = __h18_call_00290a68(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((sp + 0xcu));
    if (Z) { goto L_00198a58; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0xf8u);
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = (sp) + (0x118u);
    r1 = (0x198a48u) + (0x270u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00198a7c;
L_00198a58:;
    /* nop/hint */
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r1 = (sp) + (0xf8u);
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = (sp) + (0x118u);
    r1 = (0x198a78u) + (0x240u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_00198a7c:;
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = (r5) + ((r5 << 4u));
    r2 = (r2) + (r7);
    r0 = _cfg_rd32((r0 + 0x170u));
    s[4] = s[16];
    s[3] = s[17];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { r0 = 0x0u; }
    if (!C) { _cfg_wr32((sp + 0x138u), r0); }
    r0 = _cfg_rd32((sp + 0xf0u));
    s[2] = s[18];
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r0 = (r0) + (r8);
    s[1] = r1;
    s[0] = r0;
    r1 = 0x320202ffu;
    r2 = (sp) + (0x18u);
    r0 = 0x3u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r10 = (r10) + (0x1u);
L_00198ae0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001989cc; }
    r0 = _cfg_rd8((r11 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00198c18; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_00299084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00198b20; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_0028f460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((sp + 0x138u), r0); }
L_00198b20:;
    r0 = _cfg_rd8((r11 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00198c18; }
    r0 = _cfg_rd32((sp + 0x138u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198c18; }
    r1 = 0x34u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xf0u), r0);
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_00299084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00198cc8; }
    r0 = 0x19cu;
    r0 = _cfg_rd16((r0 + r11));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198cc8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0x7u; }
    if (!Z) { r5 = 0x8u; }
L_00198b78:;
    r1 = 0x0u;
    r0 = 0x34u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_00198c18; }
    r0 = (r5) + ((r5 << 2u));
    r1 = (r0) + ((r5 << 5u));
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + ((r1 << 1u));
    r2 = _cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00198c18; }
    r1 = (0x198bc8u) + (0xf8u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xf0u));
    r2 = (r10) + ((r10 << 4u));
    r2 = (r2) + (0x11u);
    s[4] = s[16];
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[3] = s[17];
    r1 = (r1) + (r7);
    r1 = (r1) + (r2);
    r0 = (r0) + (r8);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[18];
    r1 = 0x320202ffu;
    r2 = (sp) + (0x18u);
    r0 = 0x3u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_00198c18:;
    r0 = 0x44ea00u;
    s[0] = s[21];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x49u;
    r0 = 0x29u;
    r10 = s[0];
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r10 = (r10) + (r9);
    r2 = 0x44u;
    r1 = (r0) + (r6);
    r0 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x29u;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x46u;
    r1 = (r0) + (r6);
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x29u;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00198c9c:;
    r0 = _cfg_rd32((r4 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00198cdc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00198cd0; }
    goto L_00198dbc;
L_00198cc8:;
    r5 = 0x9u;
    goto L_00198b78;
L_00198cd0:;
    r0 = _cfg_rd8((r11 + 0x7u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_00198dbc; }
L_00198cdc:;
    r5 = 0x0u;
    r10 = 0x6u;
L_00198ce4:;
    r1 = 0x34u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r5) + ((r5 << 4u));
    r1 = (r1) + (r7);
    r2 = (r2) + (r1);
    s[0] = s[16];
    r1 = (r3) + (r8);
    r0 = _cfg_rd32((r4 + 0x5dcu));
    r3 = 0x6fu;
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_00198ce4; }
    r0 = 0x44ea00u;
    s[0] = s[21];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r4 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r7 = s[0];
    if (Z) { goto L_00198e3c; }
    r1 = 0x49u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
L_00198d60:;
    r7 = (r7) + (r9);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x44u;
    r1 = (r0) + (r6);
    r0 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x29u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x47u;
    r1 = (r0) + (r6);
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x29u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00198dbc:;
    r0 = _cfg_rd32((r4 + 0x5d0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00198e30; }
    r0 = 0x44ea00u;
    s[0] = s[21];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r4 + 0x4u));
    r8 = 0x4u;
    r5 = 0x5u;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    r7 = s[0];
    if (Z) { goto L_00198e54; }
L_00198df8:;
    r10 = 0x79u;
    r4 = (r9) + (r7);
    r3 = r4;
    r2 = r8;
    r1 = 0x29u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r4;
    r2 = r5;
    r1 = 0x29u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_00198e30:;
    sp = (sp) + (0x144u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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
L_00198e3c:;
    r1 = 0x4au;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_00198d60;
L_00198e54:;
    r0 = (r4) + (0x1d8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r8 = 0x6u; }
    if (Z) { goto L_00198df8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r5 = 0x7u; }
    goto L_00198df8;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void ui_func_00197d2c() {
    QuestUiView* work = reinterpret_cast<QuestUiView*>(script::g_UIQuestWork);

    // 0x00197D38..0x00197DA8: base offsets from the first quest panel.
    const s32 x0 = UiAnimSprite_GetPosX(&work->sprite_034);
    const s32 y0 = UiAnimSprite_GetPosY(&work->sprite_034);
    (void)UiGpu_TransformCoord(g_AsdGpuState, 0.325f);   // 0x00197D50 (result discarded)

    UiListCursor* cursor = work->field_5c4 ? &work->cursor_5fc
                                           : &work->cursor_660;
    u8* rows = work->field_5c4 ? work->rows_6c4
                               : reinterpret_cast<u8*>(work) + 0x78A;
    const s32 selected = UiListCursor_GetSelectedRow(cursor);
    const s32 scroll = UiListCursor_GetScrollOffset(cursor);
    u16 quest_id = *reinterpret_cast<u16*>(
        rows + (scroll + selected) * 2);                    // 0x00197DAC..0x00197DBC
    if (work->field_5f2 != 0) {                             // 0x00197DC0..0x00197DD4
        quest_id = work->field_97e;
    }

    // 0x00197DD8..0x00197E2C: three top panels.
    const s32 panel_y_offset = static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.32f));        // 0x3EA3D70A
    s32 anchor_x = x0;
    s32 anchor_y = y0;
    const u32 screen_state = *reinterpret_cast<const u32*>(
        reinterpret_cast<const u8*>(work) + 0x04);
    if (screen_state == 0x17 || screen_state == 0x18 ||
        screen_state == 0x19) {                             // 0x00197DF8..0x00197E08
        anchor_x += UiAnimSprite_GetPosX(&work->sprite_494);
        anchor_y += UiAnimSprite_GetPosY(&work->sprite_494);
    }
    UiSprite_DrawPanel(2, 0x29, 2, anchor_x + panel_y_offset,
                       anchor_y, 0x65);                     // 0x00197E44
    UiSprite_DrawPanel(2, 0x29, 1, x0 + static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.315f)), y0, 0x65); // 0x3EA147AE
    UiSprite_DrawPanel(2, 0x29, 0, x0 + static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.31f)), y0, 0x65);  // 0x3E9EB852

    if (quest_id == 0) {
        // 0x001984B8..0x0019853C: empty quest list.
        const s32 empty_offset = static_cast<s32>(
            UiGpu_TransformCoord(g_AsdGpuState, 0.325f));
        const s32 empty_x = x0 + UiAnimSprite_GetPosX(&work->sprite_1d8) +
                            empty_offset;
        const s32 empty_y = y0 + UiAnimSprite_GetPosY(&work->sprite_1d8);
        UiSprite_DrawPanel(2, 0x29, 3, empty_x, empty_y, 0x65);
        return;
    }

    QuestRuntimeRow* row = static_cast<QuestRuntimeRow*>(
        Quest_GetRow(quest_id));                            // 0x00197EC0
    const s32 detail_offset = static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.31f));        // 0x00197ED0

    // 0x00197EE4..0x00197F28: new/old quest marker.
    if (Quest_IsNew(quest_id)) {
        UiSprite_DrawNode(2, 0x29, 0x10, x0 + detail_offset, y0, 0x68);
    } else {
        UiSprite_DrawNode(2, 0x29, 0x0F, x0 + detail_offset, y0, 0x68);
    }

    const Npc2dLayoutNode* node = LayoutNode(0x29, 0x11); // 0x00197F2C
    Quest_DrawIcon(quest_id, x0 + detail_offset + node->x,
                   y0 + node->y, 0x6A);                     // 0x00197F54

    node = LayoutNode(0x29, 0x12);                    // 0x00197F58
    char text[0x100];
    UiFont_FormatString(text, "%s", Quest_GetTitle(quest_id)); // 0x00197F70
    UiFont_DrawText(3, 0xFFFFFFFFu, text,
                    static_cast<f32>(x0 + detail_offset + node->x),
                    static_cast<f32>(y0 + node->y),
                    1.8f, 0.0f, 1.0f);                      // 0x3EE66666

    // 0x00197FC4..0x00198040: objective bullet column.
    const s32 objective_offset = static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.305f));       // 0x3E9C28F6
    for (u32 i = 0; i < row->objective_count; ++i) {
        const Npc2dLayoutNode* marker =
            LayoutNode(0x29, 5 + (i / 2));            // 0x00197FF8
        const s32 mx = x0 + objective_offset + marker->x;
        const s32 my = y0 + marker->y;
        if ((i & 1) != 0) {
            UiSprite_DrawNode(2, 0x29, 0x0E, mx, my, 0x6A); // 0x00198024
        } else {
            UiSprite_DrawNode(2, 0x29, 0x0D, mx, my, 0x6A); // 0x001981E4
        }
    }

    const s32 desc_offset = static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.315f));       // 0x00198048
    node = LayoutNode(0x29, 0x1A);                    // 0x00198058
    UiFont_FormatString(text, "%s", Quest_GetDescription(quest_id));
    UiFont_DrawText(2, 0xFFu, text,
                    static_cast<f32>(x0 + desc_offset + node->x),
                    static_cast<f32>(y0 + node->y),
                    1.8f, 0.0f, 1.0f);                      // 0x3EE66666

    const u8* flag_table = Quest_GetFlagTable();            // 0x001980CC
    const u8 quest_flags = flag_table[0x200 + quest_id * 4];
    u16* state_ptr = reinterpret_cast<u16*>(
        reinterpret_cast<u8*>(row) + 0x154 +
        (((quest_flags >> 3) & 1) * 3) * 4);                // 0x0019811C..0x0019812C
    if ((quest_flags & 8) != 0 && *state_ptr == 0) {        // 0x00198130..0x0019813C
        state_ptr = reinterpret_cast<u16*>(
            reinterpret_cast<u8*>(row) + 0x154);
    }

    switch (*state_ptr) {                                   // 0x00198140..0x00198158
    case 1: {
        if (row->primary_target != 0) {                     // 0x00198204
            node = LayoutNode(0x29, 0x1B);
            Quest_DrawObjectiveIcon(row->primary_target,
                                    x0 + desc_offset + node->x,
                                    y0 + node->y, 0x6A);    // 0x00198238
            node = LayoutNode(0x29, 0x1C);
            UiFont_FormatString(text, "%s",
                                Quest_GetObjectiveName(row->primary_target));
            UiFont_DrawText(2, 0xFFFFFFFFu, text,
                            static_cast<f32>(x0 + desc_offset + node->x),
                            static_cast<f32>(y0 + node->y),
                            1.8f, 0.0f, 1.0f);              // 0x3EE66666
            const f32 width = Quest_MeasureText(text, 2);   // 0x001982B0
            const s32 extra = static_cast<s32>(width + 3.0f); // 0x40400000
            node = LayoutNode(0x29, 0x1B);
            UiFont_DrawFormatted(0,
                                 x0 + desc_offset + node->x + extra,
                                 y0 + node->y, 0, 7, 0x6A, "*", 0); // 0x001982F4
            char reward[0x80];
            Quest_FormatReward(reward, row->primary_reward); // 0x00198300
            UiFont_DrawText(2, 0xFFFFFFFFu, reward,
                            static_cast<f32>(x0 + desc_offset + node->x +
                                             extra + 7),
                            static_cast<f32>(y0 + node->y),
                            1.8f, 0.0f, 1.0f);              // 0x3EE66666
        } else {
            UiFont_FormatString(text, kQuestNoData, row->primary_reward); // 0x0019836C
        }
        break;
    }
    case 3: {
        char reward[0x80];
        Quest_FormatReward(reward, row->primary_reward);    // 0x00198384
        UiFont_FormatString(text, kQuestMacca, reward);     // 0x00198394
        break;
    }
    case 4: {
        UiFont_FormatString(text, "%s",
                            Quest_GetRewardItemName(row->primary_target)); // 0x001983B4
        break;
    }
    default: {
        UiFont_FormatString(text, kQuestDash);              // 0x0019815C
        break;
    }
    }

    // 0x00198168..0x001981AC: state text at node 0x1B.
    node = LayoutNode(0x29, 0x1B);
    UiFont_DrawText(2, 0xFFFFFFFFu, text,
                    static_cast<f32>(x0 + desc_offset + node->x),
                    static_cast<f32>(y0 + node->y),
                    1.8f, 0.0f, 1.0f);                      // 0x3EE66666

    // 0x001981B0..0x00198438: main quest panel.  s21 (0.32) supplies the
    // shared lower-list offset; the 0.325 call belongs to the empty path.
    const s32 lower_offset = static_cast<s32>(
        UiGpu_TransformCoord(g_AsdGpuState, 0.32f));    // 0x3EA3D70A
    s32 panel_x = x0 + lower_offset;
    s32 panel_y = y0;
    if (screen_state == 0x17 || screen_state == 0x18 ||
        screen_state == 0x19) {                             // 0x001983E0
        panel_x = x0 + lower_offset +
                  UiAnimSprite_GetPosX(&work->sprite_494);
        panel_y = y0 + UiAnimSprite_GetPosY(&work->sprite_494);
        if (screen_state == 0x18) {                         // 0x00198404
            goto draw_quest_preview;
        }
    }
    if (*reinterpret_cast<const u32*>(
            reinterpret_cast<const u8*>(work) + 0x08) == 0x18) {
        goto draw_quest_preview;                            // 0x00198410
    }

    UiSprite_DrawNode(2, 0x29, 0x23, panel_x, panel_y, 0x6A); // 0x00198438
    node = LayoutNode(0x29, 0x25);                    // 0x00198444
    UiAnimSprite_DrawAt(work->handle_5d8,
                        panel_x + node->x, panel_y + node->y,
                        0x6F, 6, 0, 1.0f);                  // 0x0019847C
    node = LayoutNode(0x29, 0x26);                    // 0x00198480
    UiAnimSprite_DrawAt(work->handle_5d8,
                        panel_x + node->x, panel_y + node->y,
                        0x6F, 6, 1, 1.0f);                  // 0x001984B4
    goto after_quest_preview;

draw_quest_preview:
    // 0x0019857C..0x00198678: 3D preview with two render-mode overrides.
    UiSprite_SetGlobalAlpha(*reinterpret_cast<const f32*>(
        reinterpret_cast<const u8*>(work) + 0x520 + 0x20)); // 0x00198580
    GpuModeSlotSet(0x2AC, static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(UiGpu_SetRenderMode(6, 1, 0))));                    // 0x002c5fa4
    UiSprite_DrawNode(2, 0x29, 0x60, panel_x, panel_y, 0x68); // 0x001985F8
    GpuModeSlotSet(0x2AC, static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(UiGpu_SetRenderMode(6, 7, 0)))); // 0x00198604
    UiSprite_SetGlobalAlpha(1.0f);                           // 0x0019864C
    UiSprite_DrawNode(2, 0x29, 0x24, panel_x, panel_y, 0x6A); // 0x0019866C

after_quest_preview:
    // 0x0019867C..0x00198784: quest availability / tracking flags.
    if ((*reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(row) + 6) != 0 &&
         Quest_IsRewardKnown(quest_id))) {
        if (Quest_GetTrackedId() == quest_id) {             // 0x001986D0
            if (screen_state == 0x0C) {                     // 0x001986E4
                Quest_DrawRewardRow(reinterpret_cast<u8*>(work) + 0x264,
                                    static_cast<f32>(desc_offset)); // 0x00198728
            } else {
                UiSprite_DrawNode(2, 0x29, 0x2A, panel_x, panel_y, 0x68);
            }
        } else if (Quest_IsNew(quest_id)) {                 // 0x00198738
            UiSprite_DrawNode(2, 0x29, 0x2B, panel_x, panel_y, 0x68); // 0x00198780
        }
    } else if (Quest_IsNew(quest_id)) {                     // 0x001986A4 / 0x00198750
        UiSprite_DrawNode(2, 0x29, 0x2B, panel_x, panel_y, 0x68);
    }

    // 0x00198784..0x001989A0: reward rows.
    if (work->field_5d0 > 0) {
        const s32 base_x = x0 + desc_offset;        // sl = 0.315 offset
        for (s32 i = 0; i < work->field_5d0; ++i) {
            if (work->field_5c8 == i) {                     // 0x0019879C
                continue;
            }
            node = LayoutNode(0x29, 0x48 + i);        // 0x001987A8
            UiSprite_DrawNode(2, 0x29, 0x40, base_x + node->x,
                              y0 + node->y, 0x65);          // 0x001987E0
            if (i == 0) {
                UiSprite_DrawNode(2, 0x29, 0x41, base_x + node->x,
                                  y0 + node->y, 0x6A);      // 0x00198850
            } else if (i == 1 &&
                       (*reinterpret_cast<const u8*>(
                            reinterpret_cast<const u8*>(row) + 7) & 0x40) != 0) {
                UiSprite_DrawNode(2, 0x29, 0x42, base_x + node->x,
                                  y0 + node->y, 0x6A);      // 0x00198894
            } else {
                UiSprite_DrawNode(2, 0x29, 0x43, base_x + node->x,
                                  y0 + node->y, 0x6A);      // 0x001988CC
            }
        }
    }

    if (work->field_5c8 == 0) {                             // 0x00198810
        node = LayoutNode(0x29, 0x34);                // 0x001988E4
        const s32 list_x = x0 + lower_offset + node->x;
        const s32 list_y = lower_offset + node->y;
        for (s32 i = 0; i < 7; ++i) {
            UiAnimSprite_DrawAt(work->handle_5d4,
                                list_x, list_y + i * 0x11,
                                0x6F, 6, i, 1.0f);          // 0x00198914
        }
        const s32 bottom_offset = static_cast<s32>(
            UiGpu_TransformCoord(g_AsdGpuState, 0.315f));   // 0x00198928
        node = LayoutNode(0x29, 0x48);                // 0x00198944
        const s32 bx = x0 + bottom_offset + node->x;
        const s32 by = y0 + node->y;
        UiSprite_DrawNode(2, 0x29, 0x44, bx, by, 0x6F);     // 0x00198974
        UiSprite_DrawNode(2, 0x29, 0x45, bx, by, 0x74);     // 0x0019899C
    } else if (work->field_5c8 == 1 &&
               (*reinterpret_cast<const u8*>(
                    reinterpret_cast<const u8*>(row) + 7) & 0x40) != 0) {
        // 0x001989B8..0x00198C18: six reward detail rows.
        s32 drawn_rows = 0;
        bool extra_line = true;                             // [sp+0x138]
        for (s32 i = 0; i < 6; ++i) {
            QuestRewardEntry reward{};
            if (Quest_GetRewardEntry(quest_id, i, &reward)) { // 0x001989D8
                node = LayoutNode(0x29, 0x34);        // 0x001989F0
                char reward_text[0x80];
                char value_text[0x80];
                Quest_FormatReward(reward_text, static_cast<u16>(reward.field_08)); // 0x001989F8..0x00198A00
                const u32 reward_value = *reinterpret_cast<const u32*>(
                    reinterpret_cast<const u8*>(row) + 0x170 + i * 8);
                Quest_FormatReward(value_text, static_cast<u16>(reward_value)); // 0x00198A0C..0x00198A14
                UiFont_FormatString(
                    text, kQuestRewardFmt,
                    (*reinterpret_cast<const u8*>(
                         reinterpret_cast<const u8*>(&reward) + 6) != 0)
                        ? Quest_GetRewardItemName(reward.item_id)
                        : Item_GetShortNameString(reward.item_id),
                    reward_text, value_text);            // 0x00198A38..0x00198A48
                if (reward.field_08 < reward_value) {       // 0x00198A7C..0x00198AA0
                    extra_line = false;
                }
                UiFont_DrawText(3, 0x320202FFu, text,
                                static_cast<f32>(x0 + lower_offset + node->x),
                                static_cast<f32>(lower_offset + node->y + i * 0x11),
                                0.58f, 0.0f, 1.0f);     // 0x3F147AE1
                ++drawn_rows;
            }
        }
        // 0x00198AEC..0x00198B1C: completed, non-expired quests clear the
        // extra-line flag.
        if (*reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(row) + 6) == 0 &&
            Quest_IsCompleted(quest_id) && !Quest_IsExpired(quest_id)) {
            extra_line = false;
        }
        // 0x00198B20..0x00198C14: one TBB row rendered below the reward
        // list.  The row index is 7 for value 1, 8 otherwise and 9 when the
        // quest is completed or +0x19C is zero (0x00198B58..0x00198CCC).
        if (*reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(row) + 6) == 0 &&
            extra_line) {
            s32 row_index;
            node = LayoutNode(0x29, 0x34);      // 0x00198B38..0x00198B40
            if (Quest_IsCompleted(quest_id)) {
                row_index = 9;
            } else {
                const u16 selector = *reinterpret_cast<const u16*>(
                    reinterpret_cast<const u8*>(row) + 0x19C);
                if (selector == 0) {
                    row_index = 9;
                } else {
                    row_index = (selector == 1) ? 7 : 8;
                }
            }
            void* sub_table = Tbb_GetGlobalSubTable(0x34, 0); // 0x00198B80
            void* payload = Tbb_GetPayloadData(sub_table);    // 0x00198B8C
            if (static_cast<u32>(row_index) < Tbb_GetRowCount(sub_table)) {
                const u8* entry = reinterpret_cast<const u8*>(payload) +
                                  static_cast<u32>(row_index) * 0x4A;
                if (entry + 1 != nullptr) {
                    UiFont_FormatString(text, "%s",
                                        reinterpret_cast<const char*>(entry + 1));
                    UiFont_DrawText(3, 0x320202FFu, text,
                                    static_cast<f32>(x0 + lower_offset +
                                                     node->x),
                                    static_cast<f32>(lower_offset + node->y +
                                                     drawn_rows * 0x11 + 0x11),
                                    0.58f, 0.0f, 1.0f);       // 0x00198BCC
                }
            }
        }

        // 0x00198C18..0x00198C98: two hint panels.
        node = LayoutNode(0x29, 0x49);                // 0x00198C38
        UiSprite_DrawNode(2, 0x29, 0x44,
                          x0 + lower_offset + node->x,
                          y0 + node->y, 0x6F);              // 0x00198C6C
        UiSprite_DrawNode(2, 0x29, 0x46,
                          x0 + lower_offset + node->x,
                          y0 + node->y, 0x74);              // 0x00198C98
    } else if (work->field_5c8 == 2 ||
               (work->field_5c8 == 1 &&
                (*reinterpret_cast<const u8*>(
                     reinterpret_cast<const u8*>(row) + 7) & 0x40) == 0)) {
        // 0x00198CDC..0x00198D28: second seven-line list.
        node = LayoutNode(0x29, 0x34);                // 0x00198CEC
        const s32 list_x = x0 + lower_offset + node->x;
        const s32 list_y = lower_offset + node->y;
        for (s32 i = 0; i < 7; ++i) {
            UiAnimSprite_DrawAt(work->handle_5dc,
                                list_x, list_y + i * 0x11,
                                0x6F, 6, i, 1.0f);          // 0x00198D1C
        }
        if (work->field_5c8 == 2) {                         // 0x00198D40
            node = LayoutNode(0x29, 0x4A);            // 0x00198E44
        } else {
            node = LayoutNode(0x29, 0x49);
            UiSprite_DrawNode(2, 0x29, 0x44,
                              x0 + lower_offset + node->x,
                              y0 + node->y, 0x6F);          // 0x00198D8C
            UiSprite_DrawNode(2, 0x29, 0x47,
                              x0 + lower_offset + node->x,
                              y0 + node->y, 0x74);          // 0x00198DB8
        }
    }

    // 0x00198DBC..0x00198E2C: bottom two panels.
    if (work->field_5d0 > 1) {
        const s32 bottom_offset = static_cast<s32>(
            UiGpu_TransformCoord(g_AsdGpuState, 0.32f));
        s32 left = 4;
        s32 right = 5;
        if (screen_state == 5 || screen_state == 4) {       // 0x00198DE8
            const s16 mode = *reinterpret_cast<const s16*>(
                reinterpret_cast<const u8*>(work) + 0x1D8 + 0x50);
            if (mode == 3 || mode == 1) {
                left = 6;
            } else if (mode == 2 || mode == 0) {
                right = 7;
            }
        }
        const s32 bx = x0 + bottom_offset;
        UiSprite_DrawPanel(2, 0x29, left, bx, y0, 0x79);    // 0x00198E14
        UiSprite_DrawPanel(2, 0x29, right, bx, y0, 0x79);   // 0x00198E2C
    }
}
#endif

// ---------------------------------------------------------------------------
// 0x001F0454: camp fusion inheritance screen
// ---------------------------------------------------------------------------

namespace {

constexpr const char* kFusionTitleA =
    "\x82\x68\x82\x8E\x82\x88\x82\x85\x82\x92\x82\x89\x82\x94\x82\x89\x82\x8E\x82\x87";
constexpr const char* kFusionTitleB =
    "\x82\x6F\x82\x81\x82\x92\x82\x85\x82\x8E\x82\x94\x81\x40\x82\x72\x82\x8B"
    "\x82\x89\x82\x8C\x82\x8C\x82\x93";
constexpr const char* kFusionMoney =
    "\x82\x6D\x82\x8F\x82\x8E\x82\x85";
constexpr const char* kFusionDash = "\x81\x7C \x81\x7C \x81\x7C";

/** 0x001F0454 uses the workspace-relative pair scan produced by
 *  0x0026AC34 into eight u16 slots at sp+0x680. */
struct FusionPairBuffer {
    u16 values[8];
};

} // namespace

extern "C" u32 __h18_call_00262a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262a44"); // 0x00262a44
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_00258308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00258308"); // 0x00258308
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74"); // 0x002b6f74
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_0026ac34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ac34"); // 0x0026ac34
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
// DECOMP_FUNC(0x001f0454, 5764)
extern "C" u32 __h18_lift_001f0454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f0454");
extern "C" u32 __h18_lift_001f0454(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1824];
    _cfg_zero_sp(sp_buf, 1824u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1824));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 56u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, r12);
    _cfg_wr32(sp + 52u, lr);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x6a0u);
    r0 = __h18_call_00262a44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_001f1aa4; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x690u), r0);
    r5 = _cfg_rd32((sp + 0x6b4u));
    r6 = _cfg_rd32((sp + 0x6b0u));
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    s[16] = 0x3f800000u;
    r3 = r6;
    r2 = 0x1u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r8 = 0x6au;
    r3 = r6;
    r2 = (r8) + (0xf9u);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x164u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r10 = 0x6fu;
    r3 = r6;
    r2 = (r8) + (0xfbu);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = (r8) + (0xfcu);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = (r8) + (0xfdu);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = (r8) + (0x100u);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = (r10) + (0xfcu);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r9 = 0x74u;
    r3 = r6;
    r2 = 0x16cu;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x168u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r11 = (sp) + (0x640u);
    r2 = (0x1f0588u) + (0x2b4u);
    r1 = (0x1f058cu) + (0x2c8u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    s[18] = 0x0u;
    r1 = (r1) + (r5);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[16];
    s[3] = s[18];
    s[2] = s[18];
    r2 = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = 0xffu;
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = (r8) + (0xffu);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r2 = (0x1f05e8u) + (0x274u);
    r1 = (0x1f05ecu) + (0x268u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r5);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[3] = s[18];
    s[2] = s[18];
    r2 = r11;
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3fcu));
    r7 = 0x55555556u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r1 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r7)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = (r9) + (0xf9u);
    r1 = (r1) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + (r1);
    r3 = (r6) - (r0);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r4) + (0x24u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3fcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r1 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r7)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = (r8) + (0x104u);
    r1 = (r1) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + (r1);
    r3 = (r6) - (r0);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x4fu;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x6bcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f06ec; }
    r0 = 0x5210u;
    r0 = _cfg_rd16((r0 + r4));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x2cu), r0);
    goto L_001f074c;
L_001f06ec:;
    r0 = _cfg_rd32((sp + 0x6ecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f0720; }
    r1 = (r4) + (0x1000u);
    r1 = (r1) + (0x390u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x2cu), r0);
    /* nop/hint */
    goto L_001f074c;
L_001f0720:;
    r0 = 0x6ce2u;
    r0 = _cfg_rd16((r0 + r4));
    r0 = (r4) + ((r0 << 3u));
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x390u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x2cu), r0);
L_001f074c:;
    r1 = 0x4du;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1f0774u) + (0xe0u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r5);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[3] = s[18];
    s[2] = s[18];
    r2 = r11;
    r1 = (~(0x0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x4eu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x0u;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1f07e0u) + (0x74u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r5);
    r0 = (r0) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[3] = s[18];
    s[2] = s[18];
    r1 = 0xf49800ffu;
    r2 = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x51u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f0888;
L_001f0888:;
    r12 = _cfg_rd32((sp + 0x2cu));
    r3 = (0x1f0894u) + (0x2dcu);
    r1 = 0x2u;
    r2 = 0x8du;
    r12 = _cfg_rd8((r12 + 0x3u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r5);
    r1 = (r0) + (r6);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x1a0u);
    r9 = 0x0u;
    r7 = r0;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001f0908; }
L_001f08dc:;
    r0 = (r4) + ((r9 << 1u));
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd16((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f0908; }
    r9 = (r9) + (0x1u);
    r0 = r7;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001f08dc; }
L_001f0908:;
    r1 = 0x1edu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r7 + 0x8u));
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r1) + (r5);
    r12 = (r2) + (r6);
    r2 = r1;
    r0 = _cfg_rd16s(r0);
    r3 = 0x8du;
    r1 = r12;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r7 + 0x8u));
    r0 = _cfg_rd32((sp + 0x2cu));
    r12 = (r1) + (r5);
    r1 = (r2) + (r6);
    r3 = 0x92u;
    r0 = _cfg_rd16(r0);
    r2 = r12;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r5 = (sp) + (0x30u);
    r1 = r5;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = (r4) + (0x9000u);
    _cfg_wr32((sp + 0x694u), r0);
    r0 = (r4) + (0x9000u);
    s[19] = 0x3e4ccccdu;
    r0 = (r0) + (0x204u);
    r6 = 0x0u;
    _cfg_wr32((sp + 0x63cu), r0);
L_001f09ac:;
    s[17] = s[16];
    r1 = (r6) + (0x100u);
    r7 = _cfg_rd32((sp + 0x6b4u));
    r8 = _cfg_rd32((sp + 0x6b0u));
    r1 = (r1) + (0x7du);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (N != V) { goto L_001f0a54; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r10 = 0x65u;
    r2 = (r10) + (0x1c4u);
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x16fu;
    r1 = 0x24u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x170u;
    r1 = 0x24u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f10d8;
L_001f0a54:;
    r0 = _cfg_rd32((sp + 0x694u));
    r0 = _cfg_rd32((r0 + 0x26cu));
    r0 = (r9) - (r0);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (N == V) { goto L_001f0aa0; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x172u;
    r1 = (r0) + (r7);
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f0d30;
L_001f0aa0:;
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x694u));
    r1 = _cfg_rd32((r1 + 0x26cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f0b50; }
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (!Z) { goto L_001f0b50; }
    r0 = _cfg_rd32((sp + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001f0adc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_001f0afc; }
    goto L_001f0b34;
L_001f0adc:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_001f0afc; }
    r0 = (0x1u) - (r0);
    s[0] = r0;
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001f0afc:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x173u;
    r1 = (r0) + (r7);
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f0d30;
L_001f0b34:;
    r0 = _cfg_rd32((sp + 0x690u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f0afc; }
    r0 = _cfg_rd32((r4 + 0x3fcu));
    r0 = (r0) - ((r0 << 2u));
    r7 = (r7) + (r0);
    goto L_001f0afc;
L_001f0b50:;
    r0 = _cfg_rd32((sp + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001f0b88; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001f0c04; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001f0c88; }
    goto L_001f0d04;
L_001f0b88:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_001f0d04; }
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r1 = (r4) + ((r6 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r0 = (r0) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0x10u));
    r0 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001f0d04; }
    r0 = (r4) + (0x2e0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = (r8) + (r0);
    r0 = (r4) + (0x2e0u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = (r7) + (r0);
    r0 = (r4) + (0x2e0u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[17] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f0d04;
L_001f0c04:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001f0d04; }
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x690u));
    r0 = (r0) + (r10);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f0c40; }
    r1 = _cfg_rd32((r4 + 0x3fcu));
    r1 = (r1) - ((r1 << 2u));
    r7 = (r7) + (r1);
L_001f0c40:;
    r1 = (r4) + ((r6 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r0 = (r0) + (0x9000u);
    r1 = _cfg_rd16((r1 + 0x10u));
    r0 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001f0d04; }
    r0 = _cfg_rd32((r4 + 0x3fcu));
    r0 = (0x5u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x690u), r0);
    goto L_001f0d04;
L_001f0c88:;
    r3 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r3, 0x5u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001f0d04; }
    r0 = _cfg_rd32((sp + 0x690u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) - ((r3 << 2u)); }
    if (!Z) { r7 = (r7) + (r0); }
    r0 = 0x7u;
L_001f0ca8:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x9000u);
    r2 = _cfg_rd16((r1 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f0cdc; }
    r1 = _cfg_rd16((r1 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f0cd0; }
    r0 = (r0) - (0x1u);
    goto L_001f0cdc;
L_001f0cd0:;
    r0 = (r0) - (0x2u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001f0ca8; }
L_001f0cdc:;
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_001f0d04; }
    r0 = (0x5u) - (r3);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x690u), r0);
L_001f0d04:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x171u;
    r1 = (r0) + (r7);
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001f0d30:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r10 = 0x65u;
    r2 = 0x16fu;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x170u;
    r1 = 0x24u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r4) + ((r6 << 1u));
    r10 = (r0) + (0x9000u);
    r0 = _cfg_rd16((r10 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f0f44; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r11 = 0x6au;
    r2 = 0x174u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x175u;
    r1 = 0x24u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = (r11) + (0x10cu);
    r1 = (r0) + (r7);
    r0 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x694u));
    r11 = 0xffu;
    r0 = _cfg_rd32((r0 + 0x26cu));
    r0 = (r9) - (r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    r0 = _cfg_rd16((r10 + 0x10u));
    if (!Z && (N == V)) { r11 = (~(0x0u)); }
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1f0e34u) + (0x3d4u);
    r0 = (sp) + (0x640u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x178u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r7);
    r0 = (r0) + (r3);
    r0 = (r0) + (r8);
    s[0] = r1;
    s[2] = r0;
    s[4] = s[17];
    r2 = (sp) + (0x640u);
    r1 = r11;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[18];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x177u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r3 = (r3) + (r12);
    r1 = (r3) + (r8);
    r0 = _cfg_rd16s((r10 + 0x10u));
    r3 = 0x74u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0x17cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd16((r10 + 0x10u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r1 = 0x4u;
    _cfg_wr32(sp, r1);
    r3 = r0;
    r1 = (sp) + (0x4u);
    r2 = (0x1f0f04u) - (0x394u);
    r0 = 0x79u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r2 = _cfg_rd16s((r11 + 0xau));
    r0 = _cfg_rd16s((r11 + 0x8u));
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r3 = 0x1u;
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001f0f34:;
    r0 = _cfg_rd32((sp + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001f10d0; }
    goto L_001f0fb8;
L_001f0f44:;
    r11 = (sp) + (0x640u);
    r1 = (0x1f0f50u) + (0x2c0u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x178u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r7);
    r0 = (r0) + (r3);
    r0 = (r0) + (r8);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[18];
    s[4] = s[17];
    r2 = r11;
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f0f34;
L_001f0fb8:;
    r0 = _cfg_rd32((r4 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001f10d0; }
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r11);
    r1 = _cfg_rd16((r10 + 0x10u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001f10d0; }
    r0 = (r4) + (0x36cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r10 = _cfg_rd32(r11);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001f1058; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_001f1058:;
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r7);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x173u;
    r1 = 0x24u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_001f10d0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_001f10d0:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001f10d8:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001f09ac; }
    r0 = (sp) + (0x6b0u);
    r11 = 0x0u;
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r2 = (r4) + (0x9000u);
    _cfg_wr32((sp + 0x680u), r11);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x684u), r11);
    _cfg_wr32((sp + 0x688u), r11);
    _cfg_wr32((sp + 0x68cu), r11);
    _cfg_wr32(sp, r11);
    r1 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_rd16(r0);
    r7 = (sp) + (0x680u);
    r2 = (r2) + (0x10u);
    r3 = r7;
    _cfg_wr32((sp + 0x28u), r2);
    r0 = __h18_call_0026ac34(r0, r1, r2, r3);
    r9 = 0x0u;
L_001f112c:;
    r0 = (r7) + ((r9 << 1u));
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f1154; }
    r0 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f1290; }
    r9 = (r9) + (0x2u);
    (void)_cfg_sub_f(r9, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001f112c; }
L_001f1154:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x0u; }
    if (!Z && (N == V)) { r10 = 0x65u; }
    if (!Z && (N == V)) { goto L_001f1298; }
    r1 = 0x197u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r8 = 0x65u;
    r2 = 0x16fu;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x170u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = (r8) + (0x10cu);
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x178u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = (0x1f11fcu) + (0x28u);
    r9 = (sp) + (0x640u);
    goto L_001f1230;
L_001f1230:;
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r7 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[18];
    s[4] = s[16];
    r1 = 0x323232ffu;
    r2 = r9;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f1394;
L_001f1290:;
    r9 = (r9) + (0x1u);
    goto L_001f1154;
L_001f1298:;
    r1 = (r8) + (0x100u);
    r1 = (r1) + (0x93u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = 0x18eu;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x18fu;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x190u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r1 = 0x6au;
    r2 = 0x191u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x192u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r6);
    r0 = (r0) + (r3);
    r1 = (r0) + (r5);
    r0 = (sp) + (0x680u);
    r0 = (r0) + ((r8 << 1u));
    r3 = 0x6fu;
    r0 = _cfg_rd16s(r0);
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r9, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001f1298; }
L_001f1394:;
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = 0x0u;
    _cfg_wr32((sp + 0x14u), r0);
L_001f13a4:;
    r0 = _cfg_rd32((sp + 0x6e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f13c4; }
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f1614; }
L_001f13c4:;
    r1 = (r8) + (0x100u);
    r1 = (r1) + (0x85u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r9 = 0x65u;
    r2 = 0x16fu;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x170u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = (r9) + (0x10cu);
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x63cu));
    /* nop/hint */
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001f1614; }
    r0 = _cfg_rd16s((r7 + 0xau));
    r9 = 0x6au;
    r2 = 0x174u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x175u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = (r9) + (0x10cu);
    r1 = (r0) + (r6);
    r0 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r10 = 0xffu;
    r1 = 0x8u;
    r0 = (r0) + (r8);
    r0 = (r4) + ((r0 << 1u));
    r9 = (r0) + (0x9000u);
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = _cfg_rd16((r9 + 0x20u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r9 + 0x20u));
    if (!Z) { r10 = (r10) + (0x840000u); }
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1f1518u) - (0x310u);
    r0 = (sp) + (0x640u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x178u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r6);
    r0 = (r0) + (r3);
    r0 = (r0) + (r5);
    s[0] = r1;
    s[2] = r0;
    s[4] = s[16];
    r2 = (sp) + (0x640u);
    r1 = r10;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[18];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x177u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r6);
    r3 = (r3) + (r12);
    r1 = (r3) + (r5);
    r0 = _cfg_rd16s((r9 + 0x20u));
    r3 = 0x74u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0x17cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd16((r9 + 0x20u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r3 = r0;
    r1 = 0x4u;
    r12 = (sp) + (0x4u);
    r2 = (0x1f15e0u) + (0x3a0u);
    r0 = 0x79u;
    _cfg_wr32(sp, r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd16s((r7 + 0x8u));
    r3 = _cfg_rd16s((r10 + 0x8u));
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r10 + 0xau));
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = (r0) + (r2);
    r2 = (r0) + (r6);
    r1 = (r1) + (r5);
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001f1614:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001f13a4; }
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r10 = (r7) + (r0);
    r0 = _cfg_rd32((sp + 0x6e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f1a30; }
    r0 = _cfg_rd32((sp + 0x63cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0x100u);
    r1 = (r1) + (0xa7u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x24u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r8 = 0x79u;
    r2 = 0x198u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = (r8) + (0x120u);
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x19au;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r8 = 0x7eu;
    r2 = 0x19bu;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x63cu));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r0 + 0x38u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = _cfg_rd16s((r7 + 0xau));
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    if (Z) { goto L_001f1ab4; }
    r2 = 0x19cu;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001f1768:;
    r1 = 0x19cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x3u;
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001f17b8; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x18u), r11);
L_001f17b8:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r9 + 0xcu));
    r1 = _cfg_rd16s((r7 + 0xau));
    r12 = _cfg_rd16s((r9 + 0xau));
    r9 = _cfg_rd16s((r9 + 0x8u));
    r8 = _cfg_rd16s((r7 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r12);
    r12 = (r8) + (r9);
    r1 = (r0) + (r6);
    r0 = (r12) + (r5);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r4) + (0xb0u);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = (r0) + (r6);
    r8 = (r0) + (r1);
    r0 = (r4) + (0xb0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r5);
    r9 = 0x83u;
    r3 = (r0) + (r1);
    r2 = 0x19eu;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001f1874; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x18u), r11);
L_001f1874:;
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x19fu;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = 0x1a0u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r4) + ((r10 << 1u));
    r8 = (r0) + (0x9000u);
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = _cfg_rd16((r8 + 0x20u));
    r9 = (~(0x0u));
    r1 = 0x8u;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = 0x8400ffu; }
    r0 = _cfg_rd16((r8 + 0x20u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r10 = (sp) + (0x640u);
    r1 = (0x1f18f8u) + (0xa0u);
    r0 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1a2u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r1) + (r2);
    r0 = (r0) + (r6);
    r1 = (r3) + (r12);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[18];
    s[4] = s[16];
    r2 = r10;
    r1 = r9;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x1a1u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f19a4;
L_001f19a4:;
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r0 = _cfg_rd16s((r8 + 0x20u));
    r1 = (r3) + (r12);
    r2 = (r2) + (r6);
    r1 = (r1) + (r5);
    r3 = 0x8du;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0x1a6u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd16((r8 + 0x20u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r3 = (0x1f19f8u) - (0x78u);
    r2 = 0x8du;
    r1 = 0x4u;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r9 + 0xau));
    r1 = _cfg_rd16s((r7 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r2 = (r2) + (r0);
    r2 = (r2) + (r6);
    r0 = (r1) + (r3);
    r1 = (r0) + (r5);
    r3 = 0x1u;
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001f1a30:;
    r0 = (r4) + (0x400u);
    r7 = (sp) + (0x24u);
    r2 = _cfg_rd16s((r0 + 0x72u));
    r1 = _cfg_rd16s((r0 + 0x74u));
    r12 = 0x97u;
    _cfg_wr32((sp + 0x20u), r2);
    _cfg_wr32((sp + 0x2cu), r11);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x28u;
    r0 = _cfg_rd16s((r0 + 0x76u));
    r7 = 0x2bu;
    r8 = 0x2au;
    r9 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x10u), r2);
    r3 = 0x29u;
    r1 = 0x27u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (sp) + (0x8u);
    r12 = 0x26u;
    r4 = 0x2cu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x24u;
    r0 = _cfg_rd32((sp + 0x63cu));
    r2 = r6;
    r1 = r5;
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
L_001f1aa4:;
    sp = (sp) + (0x6a0u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    sp = (sp) + (0x10u);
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
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001f1ab4:;
    r2 = 0x19du;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f1768;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void ui_func_001f0454(s32 x, s32 y, s32 mode, s32 flag, s32 has_target,
                      s32 slide_dir) {
    CampFusionView* work = static_cast<CampFusionView*>(Camp_GetMainWork());
    if (work == nullptr) {                                  // 0x001F0468
        return;
    }

    const s32 slide_offset = (work->field_3fc / 4) % 3;     // 0x001F062C..0x001F0658
    bool fade_latched = false;                              // [sp+0x690]

    // 0x001F046C..0x001F0568: fixed frame panels.
    UiSprite_DrawPanel(2, 0x24, 1, x, y, 0x65);
    UiSprite_DrawNode(2, 0x24, 0x163, x, y, 0x6A);
    UiSprite_DrawNode(2, 0x24, 0x164, x, y, 0x6A);
    UiSprite_DrawNode(2, 0x24, 0x165, x, y, 0x6F);
    UiSprite_DrawNode(2, 0x24, 0x166, x, y, 0x6A);
    UiSprite_DrawNode(2, 0x24, 0x167, x, y, 0x6F);
    UiSprite_DrawNode(2, 0x24, 0x16A, x, y, 0x6A);   // 0x001F0524
    UiSprite_DrawNode(2, 0x24, 0x16B, x, y, 0x6F);
    UiSprite_DrawNode(2, 0x24, 0x16C, x, y, 0x74);

    // 0x001F056C..0x001F0628: "INHERITING" / "Parent Skills".
    char text[0x100];
    const Npc2dLayoutNode* node = LayoutNode(0x24, 0x168);
    UiFont_FormatString(text, "%s", kFusionTitleA);
    UiFont_DrawText(3, 0xFFu, text,
                    static_cast<f32>(x + node->x),
                    static_cast<f32>(y + node->y),
                    0.0f, 0.0f, 1.0f);
    node = LayoutNode(0x24, 0x169);
    UiFont_FormatString(text, "%s", kFusionTitleB);
    UiFont_DrawText(3, 0xFFu, text,
                    static_cast<f32>(x + node->x),
                    static_cast<f32>(y + node->y),
                    0.0f, 0.0f, 1.0f);

    // 0x001F062C..0x001F06C8: two sliding bars and the alpha-blended frame.
    UiSprite_DrawNode(2, 0x24, 0x16D, x - slide_offset, y, 0x6F);
    UiSprite_SetGlobalAlpha(*reinterpret_cast<const f32*>(
        reinterpret_cast<const u8*>(work) + 0x24 + 0x20));  // 0x001F066C
    UiSprite_DrawNode(2, 0x24, 0x16E, x - slide_offset, y, 0x6A);
    UiSprite_SetGlobalAlpha(1.0f);
    UiSprite_DrawNode(2, 0x24, 0x4F, x, y, 0x6A);

    // 0x001F06CC..0x001F0748: resolve the row used by the whole screen.
    u8* row = nullptr;
    if (flag != 0) {
        row = static_cast<u8*>(Battle_GetTalkEntry(work->field_5210));
    } else if (slide_dir != 0) {
        const u32 packed = *reinterpret_cast<const u32*>(
            work->records_1390 + 4);
        row = static_cast<u8*>(Battle_GetTalkEntry(packed >> 2));
    } else {
        const u16 index = work->field_6ce2;
        const u8* record = work->records_1390 + index * 8;
        const u32 packed = *reinterpret_cast<const u32*>(record + 4);
        row = static_cast<u8*>(Battle_GetTalkEntry(packed >> 2));
    }

    // 0x001F074C..0x001F0828: result name, description and header count.
    node = LayoutNode(0x24, 0x4D);
    UiFont_FormatString(text, "%s",
                        Item_GetShortNameString(*reinterpret_cast<u16*>(row)));
    UiFont_DrawText(2, 0xFFFFFFFFu, text,
                    static_cast<f32>(x + node->x),
                    static_cast<f32>(y + node->y),
                    0.0f, 0.0f, 1.0f);
    node = LayoutNode(0x24, 0x4E);
    UiFont_FormatString(text, "%s",
                        Item_GetDescriptionString(*reinterpret_cast<u16*>(row), 0));
    UiFont_DrawText(2, 0xF49800FFu, text,
                    static_cast<f32>(x + node->x),
                    static_cast<f32>(y + node->y),
                    0.0f, 0.0f, 1.0f);
    node = LayoutNode(0x24, 0x51);

    // 0x001F0888..0x001F08B8: inherited-skill count.
    UiFont_DrawFormatted(0, x + node->x, y + node->y,
                         1, 2, 0x8D, "%d", row[3]);

    // 0x001F08BC..0x001F0908: leading non-zero party-slot count.
    const void* party_list = work->list_91a0;
    s32 active = 0;
    while (UiList_CountActiveRows(party_list) > 0 &&
           work->rows_9010[active] != 0) {
        ++active;
        if (UiList_CountActiveRows(party_list) <= active) {
            break;
        }
    }

    // 0x001F0908..0x001F0988: item icon, description icon and local cursor.
    node = LayoutNode(0x24, 0x1ED);
    UiSkill_DrawItemIconAndCount(*reinterpret_cast<u16*>(row),
                                 x + node->x, y + node->y, 0x8D, 0);
    Item_DrawDescriptionIcon(*reinterpret_cast<u16*>(row),
                             x + node->x, y + node->y, 0x92);

    alignas(8) u8 local_cursor_storage[0x604]{};
    UiListCursor* local_cursor =
        reinterpret_cast<UiListCursor*>(local_cursor_storage);
    UiListCursor_InitFromRow(*reinterpret_cast<u16*>(row), local_cursor);
    const s32 slot_count = UiListCursor_CountPartySlots(local_cursor);
    UiListCursor* cursor = &work->cursor_9204;

    // 0x001F09AC..0x001F10E0: eight list rows.
    for (s32 i = 0; i < 8; ++i) {
        s32 row_x = x;                                      // 0x001F09B8
        s32 row_y = y;                                      // 0x001F09B4
        f32 fade = 1.0f;                                    // 0x001F09AC
        node = LayoutNode(0x24, 0x17D + i);
        if (i >= slot_count) {
            UiSprite_DrawNode(2, 0x24, 0x229, row_x + node->x, row_y + node->y, 0x65);
            UiSprite_DrawNode(2, 0x24, 0x16F, row_x + node->x, row_y + node->y, 0x65);
            UiSprite_DrawNode(2, 0x24, 0x170, row_x + node->x, row_y + node->y, 0x65);
            continue;
        }

        if (i < active - work->count_926c) {                // 0x001F0A54..0x001F0A64
            UiSprite_DrawNode(2, 0x24, 0x172, row_x + node->x, row_y + node->y, 0x65);
        } else if (UiListCursor_GetRowCount(cursor) > work->count_926c &&
                   i == active) {                           // 0x001F0AA0..0x001F0ABC
            if (mode == 1) {                                // 0x001F0AC0
                if (work->field_3fc < 1) {
                    fade = static_cast<f32>(1 - work->field_3fc);
                    UiSprite_SetGlobalAlpha(fade);
                }
            } else if (mode == 2 || mode == 3) {
                if (fade_latched) {
                    row_y += work->field_3fc * -3;              // 0x001F0B40..0x001F0B48
                }
            }
            UiSprite_DrawNode(2, 0x24, 0x173, row_x + node->x, row_y + node->y, 0x65);
        } else {
            if (mode == 1) {                                // 0x001F0B88
                if (work->field_3fc >= 1) {
                    const s32 sel = UiListCursor_GetSelectedRow(cursor) +
                                    UiListCursor_GetScrollOffset(cursor);
                    if (work->rows_9010[i] == work->rows_9020[sel]) {
                        row_x += UiAnimSprite_GetPosX(&work->sprite_2e0);
                        row_y += UiAnimSprite_GetPosY(&work->sprite_2e0);
                        fade = *reinterpret_cast<const f32*>(
                            reinterpret_cast<const u8*>(work) + 0x2E0 + 0x20);
                        UiSprite_SetGlobalAlpha(fade);
                    }
                }
            } else if (mode == 2) {                         // 0x001F0C04
                if (work->field_3fc <= 5) {
                    if (fade_latched) {
                        row_y += work->field_3fc * -3;          // 0x001F0C34..0x001F0C3C
                    }
                    const s32 sel = UiListCursor_GetSelectedRow(cursor) +
                                    UiListCursor_GetScrollOffset(cursor);
                    if (work->rows_9010[i] == work->rows_9020[sel]) {
                        fade = static_cast<f32>(5 - work->field_3fc) * 0.2f;
                        UiSprite_SetGlobalAlpha(fade);
                        fade_latched = true;
                    }
                }
            } else if (mode == 3) {                         // 0x001F0C88
                if (work->field_3fc <= 5) {
                    if (fade_latched) {
                        row_y += work->field_3fc * -3;
                    }
                    s32 last = 7;
                    while (last > -1) {                     // 0x001F0CA4..0x001F0CD8
                        if (work->rows_9010[last] != 0) {
                            break;
                        }
                        if (work->rows_9010[last - 1] != 0) {
                            --last;
                            break;
                        } else {
                            last -= 2;
                            if (last <= -1) {
                                break;
                            }
                        }
                    }
                    if (i == last) {
                        fade = static_cast<f32>(5 - work->field_3fc) * 0.2f;
                        UiSprite_SetGlobalAlpha(fade);
                        fade_latched = true;
                    }
                }
            }
            UiSprite_DrawNode(2, 0x24, 0x171, row_x + node->x, row_y + node->y, 0x65);
        }

        UiSprite_DrawNode(2, 0x24, 0x16F, row_x + node->x, row_y + node->y, 0x65);
        UiSprite_DrawNode(2, 0x24, 0x170, row_x + node->x, row_y + node->y, 0x65);

        if (work->rows_9010[i] != 0) {
            // 0x001F0D7C..0x001F0F30
            UiSprite_DrawNode(2, 0x24, 0x174, row_x + node->x, row_y + node->y, 0x6A);
            UiSprite_DrawNode(2, 0x24, 0x175, row_x + node->x, row_y + node->y, 0x6A);
            UiSprite_DrawNode(2, 0x24, 0x176, row_x + node->x, row_y + node->y, 0x6F);

            const u32 color = (active - work->count_926c > i) ? 0xFFFFFFFFu
                                                               : 0xFFu; // 0x001F0E1C..0x001F0E20
            UiFont_FormatString(text, "%s",
                                Item_GetNameString(work->rows_9010[i]));
            const Npc2dLayoutNode* name_node =
                LayoutNode(0x24, 0x178);              // 0x001F0E38
            UiFont_DrawText(2, color, text,
                            static_cast<f32>(row_x + node->x + name_node->x),
                            static_cast<f32>(row_y + node->y + name_node->y),
                            0.0f, 0.0f, fade);              // 0x001F0E8C
            const Npc2dLayoutNode* icon_node =
                LayoutNode(0x24, 0x177);              // 0x001F0E90
            UiParty_DrawDemonBars(
                static_cast<s16>(work->rows_9010[i]),
                row_x + node->x + icon_node->x,
                row_y + node->y + icon_node->y, 0x74, 0, 0);
            const Npc2dLayoutNode* id_node =
                LayoutNode(0x24, 0x17C);              // 0x001F0ED4
            UiFont_DrawFormatted(1,
                                 row_x + node->x + id_node->x,
                                 row_y + node->y + id_node->y,
                                 1, 4, 0x79, "%d",
                                 Party_GetDemonActiveIndex(
                                     static_cast<s16>(work->rows_9010[i])));
        } else {
            // 0x001F0F44..0x001F0FB4
            UiFont_FormatString(text, "%s", kFusionDash);
            const Npc2dLayoutNode* dash_node =
                LayoutNode(0x24, 0x178);
            UiFont_DrawText(2, 0xFFu, text,
                            static_cast<f32>(row_x + node->x + dash_node->x),
                            static_cast<f32>(row_y + node->y + dash_node->y),
                            0.0f, 0.0f, fade);
        }

        if (mode == 1) {                                    // 0x001F0F34..0x001F0F40
            if (work->field_3fc >= 5) {
                const s32 sel = UiListCursor_GetSelectedRow(cursor) +
                                UiListCursor_GetScrollOffset(cursor);
                if (work->rows_9010[i] == work->rows_9020[sel]) {
                    UiSprite_SetGlobalAlpha(*reinterpret_cast<const f32*>(
                        reinterpret_cast<const u8*>(work) + 0x36C + 0x20));
                    GpuModeSlotSet(0x2AC, static_cast<u32>(
                        reinterpret_cast<std::uintptr_t>(
                            UiGpu_SetRenderMode(6, 1, 0)))); // 0x001F101C
                    UiSprite_DrawNode(2, 0x24, 0x173,
                                      row_x + node->x, row_y + node->y, 0x65);
                    GpuModeSlotSet(0x2AC, static_cast<u32>(
                        reinterpret_cast<std::uintptr_t>(
                            UiGpu_SetRenderMode(6, 7, 0)))); // 0x001F1094
                }
            }
        }
        UiSprite_SetGlobalAlpha(1.0f);                      // 0x001F10D0
    }

    // 0x001F10E4..0x001F1390: inherited-skill pair list.
    FusionPairBuffer pairs{};
    Item_BuildFusionPairList(*reinterpret_cast<u16*>(row), row[3],
                             work->rows_9010, &pairs, 0);   // 0x0026ac34
    s32 pair_count = 0;
    while (pair_count < 8) {
        if (pairs.values[pair_count] == 0) {
            break;
        }
        if (pairs.values[pair_count + 1] == 0) {
            ++pair_count;
            break;
        }
        pair_count += 2;
    }

    if (pair_count > 0) {
        for (s32 i = 0; i < pair_count; ++i) {
            node = LayoutNode(0x24, 0x193 + i);       // 0x001F1298
            UiSprite_DrawNode(2, 0x24, 0x18E, x + node->x, y + node->y, 0x65);
            UiSprite_DrawNode(2, 0x24, 0x18F, x + node->x, y + node->y, 0x65);
            UiSprite_DrawNode(2, 0x24, 0x190, x + node->x, y + node->y, 0x65);
            UiSprite_DrawNode(2, 0x24, 0x191, x + node->x, y + node->y, 0x6A);
            const Npc2dLayoutNode* pair_node =
                LayoutNode(0x24, 0x192);              // 0x001F1340
            UiParty_DrawDemonBars(static_cast<s16>(pairs.values[i]),
                                  x + node->x + pair_node->x,
                                  y + node->y + pair_node->y,
                                  0x6F, 0, 0);
        }
    } else {
        // 0x001F1164..0x001F128C
        node = LayoutNode(0x24, 0x197);
        UiSprite_DrawNode(2, 0x24, 0x16F, x + node->x, y + node->y, 0x65);
        UiSprite_DrawNode(2, 0x24, 0x170, x + node->x, y + node->y, 0x65);
        UiSprite_DrawNode(2, 0x24, 0x171, x + node->x, y + node->y, 0x65); // 0x001F11C4
        const Npc2dLayoutNode* money_node =
            LayoutNode(0x24, 0x178);                  // 0x001F11E4
        UiFont_FormatString(text, "%s", kFusionMoney);
        UiFont_DrawText(2, 0x323232FFu, text,
                        static_cast<f32>(x + node->x + money_node->x),
                        static_cast<f32>(y + node->y + money_node->y),
                        0.0f, 0.0f, 1.0f);                  // 0x001F1280
    }

    // 0x001F1394..0x001F161C: eight lower rows.
    const s32 lower_scroll = UiListCursor_GetScrollOffset(cursor);
    for (s32 i = 0; i < 8; ++i) {
        if (has_target != 0 && UiListCursor_GetSelectedRow(cursor) == i) {
            continue;                                       // 0x001F13A4..0x001F13C0
        }
        node = LayoutNode(0x24, 0x185 + i);           // 0x001F13C4
        UiSprite_DrawNode(2, 0x24, 0x16F, x + node->x, y + node->y, 0x65);
        UiSprite_DrawNode(2, 0x24, 0x170, x + node->x, y + node->y, 0x65);
        UiSprite_DrawNode(2, 0x24, 0x171, x + node->x, y + node->y, 0x65);

        if (UiList_CountActiveRows(party_list) > i) {       // 0x001F1450
            UiSprite_DrawNode(2, 0x24, 0x174, x + node->x, y + node->y, 0x6A);
            UiSprite_DrawNode(2, 0x24, 0x175, x + node->x, y + node->y, 0x6A);
            UiSprite_DrawNode(2, 0x24, 0x176, x + node->x, y + node->y, 0x6F);
            const u16 entry = work->rows_9020[lower_scroll + i];
            const u32 color =
                UiArray_ContainsU16(work->rows_9010, 8, entry) != 0
                    ? 0x008400FFu : 0xFFFFFFFFu;            // 0x001F14F8..0x001F1504
            UiFont_FormatString(text, "%s", Item_GetNameString(entry));
            const Npc2dLayoutNode* name_node =
                LayoutNode(0x24, 0x178);              // 0x001F151C
            UiFont_DrawText(2, color, text,
                            static_cast<f32>(x + node->x + name_node->x),
                            static_cast<f32>(y + node->y + name_node->y),
                            0.0f, 0.0f, 1.0f);              // 0x001F1570
            const Npc2dLayoutNode* icon_node =
                LayoutNode(0x24, 0x177);              // 0x001F1574
            UiParty_DrawDemonBars(static_cast<s16>(entry),
                                  x + node->x + icon_node->x,
                                  y + node->y + icon_node->y,
                                  0x74, 0, 0);
            const Npc2dLayoutNode* id_node =
                LayoutNode(0x24, 0x17C);              // 0x001F15B4
            UiFont_DrawFormatted(1,
                                 x + node->x + id_node->x,
                                 y + node->y + id_node->y,
                                 1, 4, 0x79, "%d",
                                 Party_GetDemonActiveIndex(
                                     static_cast<s16>(entry)));
        }
    }

    // 0x001F1620..0x001F1A2C: selected lower-row detail.
    const s32 lower_selected = UiListCursor_GetScrollOffset(cursor) +
                               UiListCursor_GetSelectedRow(cursor);
    if (has_target != 0) {
        node = LayoutNode(0x24, 0x1A7 +
                                UiListCursor_GetSelectedRow(cursor)); // 0x001F164C
        UiSprite_SetGlobalAlpha(*reinterpret_cast<const f32*>(
            reinterpret_cast<const u8*>(work) + 0x24 + 0x20)); // 0x001F1664
        UiSprite_DrawNode(2, 0x24, 0x198, x + node->x, y + node->y, 0x79);
        UiSprite_DrawNode(2, 0x24, 0x199, x + node->x, y + node->y, 0x79);
        UiSprite_DrawNode(2, 0x24, 0x19A, x + node->x, y + node->y, 0x79);
        UiSprite_SetGlobalAlpha(1.0f);                      // 0x001F16E4
        UiSprite_DrawNode(2, 0x24, 0x19B, x + node->x, y + node->y, 0x7E);

        const s16 touch = *reinterpret_cast<const s16*>(
            reinterpret_cast<const u8*>(work) + 0x400 + 0x38 +
            UiListCursor_GetSelectedRow(cursor) * 2);       // 0x001F1720
        const s32 touch_state = UiTouch_GetRegionTouchState(touch);
        if (touch_state == 1 || touch_state == 2 || touch_state == 6) {
            UiSprite_DrawNode(2, 0x24, 0x19D, x + node->x, y + node->y, 0x7E);
        } else {
            UiSprite_DrawNode(2, 0x24, 0x19C, x + node->x, y + node->y, 0x7E);
        }

        const Npc2dLayoutNode* panel_node =
            LayoutNode(0x24, 0x19C);                  // 0x001F1768
        const s16* rect = reinterpret_cast<const s16*>(panel_node->extra);
        GpuModeSlotSet(0x30C, 3);                                  // 0x001F1780
        const Npc2dLayoutNode* detail_node =
            LayoutNode(0x24, 0x1A7 +
                             UiListCursor_GetSelectedRow(cursor));
        UiScissor_SetRect(x + detail_node->x + panel_node->x,
                          y + detail_node->y + panel_node->y,
                          rect[0], rect[1], 1);             // 0x001F17EC
        const s32 panel19e_x = x + UiAnimSprite_GetPosX(&work->sprite_0b0) +
                               panel_node->x;            // 0x001F17F8..0x001F181C
        const s32 panel19e_y = y + UiAnimSprite_GetPosY(&work->sprite_0b0) +
                               panel_node->y;
        UiSprite_DrawNode(2, 0x24, 0x19E, panel19e_x, panel19e_y, 0x83); // 0x001F1830
        GpuModeSlotSet(0x30C, 0);                                  // 0x001F183C

        node = panel_node;                                  // r7 := node 0x19C
        UiSprite_DrawNode(2, 0x24, 0x19F, x + node->x, y + node->y, 0x83);
        UiSprite_DrawNode(2, 0x24, 0x1A0, x + node->x, y + node->y, 0x83);

        const u16 entry = work->rows_9020[lower_selected];
        const u32 color = UiArray_ContainsU16(work->rows_9010, 8, entry) != 0
                              ? 0x008400FFu : 0xFFFFFFFFu; // 0x001F18D4..0x001F18DC
        UiFont_FormatString(text, "%s", Item_GetNameString(entry));
        const Npc2dLayoutNode* name_node =
            LayoutNode(0x24, 0x1A2);                  // 0x001F1904
        UiFont_DrawText(3, color, text,
                        static_cast<f32>(x + node->x + name_node->x),
                        static_cast<f32>(y + node->y + name_node->y),
                        0.0f, 0.0f, 1.0f);                  // 0x001F1950
        const Npc2dLayoutNode* icon_node =
            LayoutNode(0x24, 0x1A1);                  // 0x001F1958
        UiParty_DrawDemonBars(static_cast<s16>(entry),
                              x + node->x + icon_node->x,
                              y + node->y + icon_node->y,
                              0x8D, 0, 0);
        const Npc2dLayoutNode* id_node =
            LayoutNode(0x24, 0x1A6);                  // 0x001F19DC
        UiFont_DrawFormatted(1,
                             x + node->x + id_node->x,
                             y + node->y + id_node->y,
                             1, 4, 0x8D, "%d",
                             Party_GetDemonActiveIndex(static_cast<s16>(entry)));
    }

    // 0x001F1A30..0x001F1AA0: scrollbar.  The twelve stack words are the
    // node-id pair table (0x2A/0x2B/0x2C/0x26/0x28/0x27/0x29), the three
    // workspace heights at +0x476/+0x472/+0x474, prio 0x97 and the trailing 0.
    UiScrollBar_Draw(cursor, x, y, 0x24,
                     0x2A, 0x2B, 0x2C, 0x26, 0x28, 0x27, 0x29,
                     work->field_476, work->field_472, work->field_474,
                     0x97, 0);
    (void)slide_dir;
}
#endif

} // namespace smt4::ui
