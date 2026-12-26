#include "engine/asd_text.h"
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

extern "C" u32 __h18_call_001eb498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001eb498"); // 0x001eb498
extern "C" u32 __h18_call_00210878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00210878"); // 0x00210878
extern "C" u32 __h18_call_00248130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00248130"); // 0x00248130
extern "C" u32 __h18_call_002ae6b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae6b0"); // 0x002ae6b0
extern "C" u32 __h18_call_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aed40"); // 0x002aed40
extern "C" u32 __h18_call_002b3398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b3398"); // 0x002b3398
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002d602c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d602c"); // 0x002d602c


extern "C" u32 __h18_call_00121b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00121b80"); // 0x00121b80
extern "C" u32 __h18_call_00121d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00121d58"); // 0x00121d58
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0


extern "C" u32 __h18_call_00100238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00100238"); // 0x00100238
extern "C" u32 __h18_call_001182c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001182c0"); // 0x001182c0
extern "C" u32 __h18_call_002bc2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bc2c4"); // 0x002bc2c4
extern "C" u32 __h18_call_002bda00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bda00"); // 0x002bda00
extern "C" u32 __h18_call_002bda10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bda10"); // 0x002bda10
extern "C" u32 __h18_call_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_002bda1c"); // 0x002bda1c
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978



extern "C" u32 __h18_call_00259d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00259d88"); // 0x00259d88
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_00296ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00296ef8"); // 0x00296ef8
extern "C" u32 __h18_call_00296f18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00296f18"); // 0x00296f18
extern "C" u32 __h18_call_002b2814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdList_func_002b2814"); // 0x002b2814
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c4460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4460"); // 0x002c4460
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002d567c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d567c"); // 0x002d567c


// ---------------------------------------------------------------------------
// Observed call targets (addresses are the branch targets in code.bin)
// ---------------------------------------------------------------------------

extern "C" {
    // CRT / memory
    void  Crt_SetEncoding(s32 mode, const char* name);                      // 0x00100238
    void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);         // 0x002c4b84
    void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);    // 0x002c54f0
    void  AsdMem_Zero(void* ptr, u32 size);                                 // 0x002c4b30
    void  AsdMem_Free(void* ptr);                                           // 0x002c4360
    void  AsdRef_Dec(void* object);                                         // 0x002c0a6c
    void* AsdRef_Get(void* handle);                                         // 0x002c0ac8

    // AsdFont
    smt4::engine::AsdFontEntry* AsdFont_GetEntry(u32 index);                // 0x002aed40
    void* AsdFont_CreateInfo();                                             // 0x00121d58
    int   AsdFont_Parse(smt4::engine::AsdFontInfo* info, const void* data);  // 0x00121b80
    void* AsdFont_GetGlyph(smt4::engine::AsdFontEntry* entry, u32 code);    // 0x00248130
    void* AsdTexture_Create(u32 kind);                                      // 0x002bd940
    void* AsdTexture_Finalize(void* texture);                               // 0x002bd730

    // AsdText
    int   AsdText_IsControlCode(u32 code);                                  // 0x002ae6b0
    u32   AsdText_Utf8ToCodes(const char* src, u16* dst, u32 mode);         // 0x001eb498
    u32   AsdText_SerializeCodes(const u16* src, u16* dst, u32 mode);       // 0x002d602c
    u8*   AsdText_ConvertName(u8* dst, u32 size, const char* src,
                              u32* state);                                  // 0x002b2574 (Thumb)
    int   AsdText_UpdateLayout(smt4::engine::AsdText* text);                // 0x002b3398
    void  AsdText_ClearGlobalState();                                       // 0x00210878

    // AsdListBox / UI
    void* AsdList_func_002b2814(void* list, void* item, void* callback);    // 0x002b2814
    smt4::ui::AsdListBoxItem* AsdListBox_FindItem(void* handle, u32 id);    // 0x00254ff0
    void  AsdListBox_Relayout(void* handle);                                // 0x00259d88
    void  AsdListBox_AdvanceCounter(void* field);                           // 0x002d567c
    u32   AsdUi_IsRegistered(void* handle);                                 // 0x002bf41c
    void  AsdText_ResetGlobals();                                           // 0x002bc2c4
    void  AsdScriptText_SetChannels(void* obj, u32 a1, u32 a2, f32 value);  // 0x002bda00
    void  AsdScriptText_SetColor(void* obj, u32 color);                     // 0x002bda10
    void* AsdScriptText_Create(u32 index);                                  // 0x002bda1c
    void  AsdScriptText_SetPlacement(void* obj, u32 a1, u32 a2, f32 value); // 0x001182c0
    // The 0x002C3344 / 0x002C32F8 layout helpers are declared canonically as
    // UiSpriteGroup_Init / UiSpriteGroup_BindTable in engine/asd_symbols.h.
    void  AsdLayout_Setup(void* block, s32 a1, s32 a2);                     // 0x00296f18
    void  AsdLayout_SetupSlots(void* block, u8 a1, u8 a2, u8 a3, u8 a4);    // 0x00296ef8
}

// Scratch buffers used by the two-pass code conversion in
// AsdText_func_00286c5c: UTF-8 -> intermediate (0x004DAF08) -> big-endian
// usable code buffer (0x004DCF08).
extern u16 g_AsdTextDecodeBuffer[];         // 0x004DAF08
extern u16 g_AsdTextCodeBuffer[];           // 0x004DCF08

// Control-code expansion tables (8 entries each).
extern void* g_AsdTextCodeTable[8];         // 0x004DAEE8
extern u16 g_AsdTextCodeChars[8];           // 0x004DEF18
extern s32 g_AsdTextCodeCounts[8];          // 0x004DEF28

namespace smt4::engine {

AsdFontManager g_AsdFontManager{};          // 0x00464A70
AsdTextCodes g_AsdTextCodes{};              // 0x00464D48

// These short entry points mutate still-unidentified words in the shared
// text-code table. Keep the base opaque so ARM codegen retains the original
// shared literal and field displacement.
// DECOMP_FUNC(0x0010af38, 16)
void AsdText_SetCodeField14(u32 val) {
    auto* codes = reinterpret_cast<volatile AsdTextCodes*>(0x00464D48);
    asm volatile("" : "+r"(codes));
    codes->field_14 = val;
}

// DECOMP_FUNC(0x0010a6fc, 16)
void AsdText_SetCodeField1C(u32 val) {
    auto* codes = reinterpret_cast<volatile AsdTextCodes*>(0x00464D48);
    asm volatile("" : "+r"(codes));
    codes->field_1c = val;
}

// DECOMP_FUNC(0x0010b340, 16)
void AsdText_SetCodeField30(u32 val) {
    auto* codes = reinterpret_cast<volatile AsdTextCodes*>(0x00464D48);
    asm volatile("" : "+r"(codes));
    codes->field_30 = val;
}
// DECOMP_FUNC(0x0010a588, 152)


// ---------------------------------------------------------------------------
// AsdFont
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_0010a588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdFont_func_0010a588");
extern "C" u32 __h18_lift_0010a588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r1 = (0x10a598u) + (0x44u);
    r0 = 0x2u;
    r0 = __h18_call_00100238(r0, r1, r2, r3);
    r5 = 0x464a70u;
    r0 = 0x2cu;
    r1 = 0x269u;
    _cfg_wr32((r5 + 0x4u), r4);
    r4 = (r4) * (r0);
    r0 = (0x10a5b8u) + (0x34u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = r4;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

[[maybe_unused]] static int AsdFont_func_002c4710_Decompiled(
    u32 index, const void* data)
{
    // 0x002c4718: `ldr r1,[r1]` / `ldr r1,[r1,#4]` with the count compared
    // unsigned (`bls` = count <= index).
    if (g_AsdFontManager.entries == nullptr || g_AsdFontManager.count <= index)
        return 0;

    AsdFontEntry* entry = (AsdFontEntry*)((u8*)g_AsdFontManager.entries
                                          + index * 0x2C);
    if (entry == nullptr)
        return 0;

    if (entry->resource != nullptr) {
        if (entry->textures != nullptr) {
            for (u32 i = 0; i < entry->texture_count; ++i) {
                AsdFontTexture* texture = entry->textures[i];
                texture->data = nullptr;            // `str r8,[r0,#0x24]`
                AsdRef_Dec(texture);                // 0x002c0a6c
            }
            AsdMem_Free(entry->textures);           // 0x002c4360
            entry->textures = nullptr;
        }
        if (entry->info != nullptr) {
            // Virtual slot +0x04 of the info object (0x002c47ac/0x002c47b4).
            void** vtable = *(void***)entry->info;
            ((void (*)(AsdFontInfo*))vtable[1])(entry->info);
            entry->info = nullptr;
        }
        if (entry->resource != nullptr) {
            AsdMem_Free(entry->resource);
            entry->resource = nullptr;
        }
        entry->chunk = nullptr;                     // `str r8,[r4,#4]`
    }

    entry->resource = const_cast<void*>(data);

    void* info = AsdMemory_func_002c23f8(0x18);
    if (info != nullptr)
        info = AsdFont_CreateInfo();                // 0x00121d58
    entry->info = (AsdFontInfo*)info;

    // 0x002c47f8: a zero parse result ends the routine early with success.
    if (AsdFont_Parse(entry->info, entry->resource) == 0)
        return 1;

    // Linear scan for the chunk tagged "FINF" (0x464E4946), stride from the
    // word at +0x04.  ARM tests the tag additively (`adds r5,r5,#0xb9b1b6ba`;
    // zero means 0x464E4946).  The surviving pointer is cursor + 8
    // (0x002c483c).
    u8* cursor = (u8*)entry->resource + *(u16*)((u8*)entry->resource + 6);
    u32 chunk_count = *(u16*)((u8*)entry->resource + 0x10);
    u8* found = nullptr;
    for (u32 i = 0; i < chunk_count; ++i) {
        u32 tag = *(u32*)cursor;
        u32 next = *(u32*)(cursor + 4);
        if (tag == 0x464E4946)
            found = cursor + 8;
        cursor += next;
    }
    entry->chunk = found;

    // 0x002c4850: no null check before dereferencing found + 8.
    AsdFontHeader* header =
        *(AsdFontHeader**)(found + 8);

    entry->textures = (AsdFontTexture**)AsdMem_AllocAlign(
        0x100, 0x100, 0, (u32)header->glyph_count * 4, 1);
    entry->texture_count = header->glyph_count;
    entry->field_28 = 0.0f;
    entry->format = header->format;

    // 12-entry jump table at 0x002C48A8.  Entries 6, 7, 10 and the default
    // (format >= 12) share the four-instruction body at 0x002C4A7C.
    switch (header->format) {
    case 0:
        entry->field_18 = 0x6752;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x20;
        break;
    case 1:
        entry->field_18 = 0x6754;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x18;
        break;
    case 2:
        entry->field_18 = 0x6752;
        entry->field_1c = 0x8034;
        entry->field_20 = 0x10;
        break;
    case 3:
        entry->field_18 = 0x6754;
        entry->field_1c = 0x8363;
        entry->field_20 = 0x10;
        break;
    case 4:
        entry->field_18 = 0x6752;
        entry->field_1c = 0x8033;
        entry->field_20 = 0x10;
        break;
    case 5:
        entry->field_18 = 0x6758;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x10;
        break;
    case 8:
        entry->field_18 = 0x6756;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x08;
        break;
    case 9:
        entry->field_18 = 0x6758;
        entry->field_1c = 0x6758 + 8;   // `add r1,r2,#8` with r2=0x6758
        entry->field_20 = 0x08;
        break;
    case 11:
        entry->field_18 = 0x6756;
        entry->field_1c = 0x6756 + 0x0B; // `add r1,r2,#0xb` with r2=0x6756
        entry->field_20 = 0x04;
        break;
    case 6:
    case 7:
    case 10:
    default:
        entry->field_18 = 0x6756;
        entry->field_1c = 0x1401;
        entry->field_20 = 0;
        // 0x002c4a7c stores the three words then branches straight to
        // 0x002c4a74 (`mov r0,#1`), skipping the encoding byte and the
        // texture loop.
        return 1;
    }

    // 0x002c49d8: `sub r0,r2,#0x6700; subs r0,r0,#0x56` == compare with 0x6756.
    entry->encoding = (entry->field_18 == 0x6756) ? 2 : 1;

    u32 offset = 0;
    for (u32 i = 0; i < entry->texture_count; ++i) {
        AsdFontTexture* texture = (AsdFontTexture*)AsdTexture_Create(0);
        entry->textures[i] = texture;

        texture->field_04 = 0xDE1;
        texture->field_08 = 0x10000;
        texture->field_0c = 0x2000000;
        texture->field_10 = 0;
        texture->width = header->width;
        texture->height = header->height;
        texture->field_1c = entry->field_18;
        texture->field_20 = entry->field_1c;
        texture->data = (u8*)header->glyph_data + offset;
        texture->field_28 = header->glyph_stride;

        AsdTexture_Finalize(texture);

        offset += header->glyph_stride;
    }

    return 1;
}

// Preserve the resource/chunk/format reconstruction above alongside the
// exact optimized ARM entry and its in-function constants.
// DECOMP_FUNC(0x002c4710, 1004)
extern "C" u32 __h18_lift_002c4710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdFont_func_002c4710");
extern "C" u32 __h18_lift_002c4710(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r6 = r1;
    r1 = 0x464a70u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!C || Z) { goto L_002c48d8; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r4 = _cfg_add_f(r2, (r0 << 2u), N, Z, C, V);
    if (Z) { goto L_002c48d8; }
    r0 = _cfg_rd32(r4);
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c47d4; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c47a0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!C || Z) { goto L_002c4794; }
L_002c476c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32((r0 + (r5 << 2u)));
    _cfg_wr32((r0 + 0x24u), r8);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_002c476c; }
L_002c4794:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r8);
L_002c47a0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c47bc; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
L_002c47bc:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c47d0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r8);
L_002c47d0:;
    _cfg_wr32((r4 + 0x4u), r8);
L_002c47d4:;
    r0 = 0x18u;
    _cfg_wr32(r4, r6);
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_00121d58(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = _cfg_rd32(r4);
    r0 = __h18_call_00121b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002c4a74; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r7 = 0x1u;
    r2 = r1;
    r12 = _cfg_rd16((r0 + 0x6u));
    r3 = _cfg_rd16((r0 + 0x10u));
    r0 = (r0) + (r12);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0xb9b1b6bau; }
    if (Z || (N != V)) { goto L_002c484c; }
L_002c482c:;
    r5 = _cfg_rd32(r0);
    r2 = (r2) + (0x1u);
    r5 = _cfg_add_f(r5, r12, N, Z, C, V);
    r5 = _cfg_rd32((r0 + 0x4u));
    if (Z) { r1 = (r0) + (0x8u); }
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    r0 = (r0) + (r5);
    if (!Z && (N == V)) { goto L_002c482c; }
L_002c484c:;
    _cfg_wr32((r4 + 0x4u), r1);
    r5 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x10du;
    r0 = _cfg_rd16((r5 + 0x8u));
    r6 = (r0 << 2u);
    r0 = (0x2c4868u) + (0x238u);
    r0 = r0;
    r1 = 0x100u;
    r3 = r6;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd16((r5 + 0x8u));
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0x28u), s[0]);
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    _cfg_wr16((r4 + 0x14u), r0);
    if (!C) { switch (r0) { case 0u: goto L_002c4988; case 1u: goto L_002c49c0; case 2u: goto L_002c496c; case 3u: goto L_002c49a4; case 4u: goto L_002c4950; case 5u: goto L_002c4934; case 6u: goto L_002c4a7c; case 7u: goto L_002c4a7c; case 8u: goto L_002c48fc; case 9u: goto L_002c4918; case 10u: goto L_002c4a7c; case 11u: goto L_002c48e0; default: break; } }
    goto L_002c4a7c;
L_002c48d8:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002c48e0:;
    r2 = 0x6756u;
    r0 = 0x4u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = (r2) + (0xbu);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c48fc:;
    r1 = 0x1401u;
    r2 = 0x6756u;
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c4918:;
    r2 = 0x6758u;
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = (r2) + (0x8u);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c4934:;
    r1 = 0x1401u;
    r2 = 0x6758u;
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c4950:;
    r1 = 0x8033u;
    r2 = 0x6752u;
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c496c:;
    r1 = 0x8034u;
    r2 = 0x6752u;
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c4988:;
    r1 = 0x1401u;
    r2 = 0x6752u;
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c49a4:;
    r1 = 0x8363u;
    r2 = 0x6754u;
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
    goto L_002c49d8;
L_002c49c0:;
    r1 = 0x1401u;
    r2 = 0x6754u;
    r0 = 0x18u;
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r2);
L_002c49d8:;
    r0 = (r2) - (0x6700u);
    r0 = _cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r4 + 0x24u), r7); }
    if (Z) { _cfg_wr8((r4 + 0x24u), r0); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r7 = 0x0u;
    r6 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_002c4a74; }
    r9 = 0xde1u;
    r10 = 0x10000u;
    r11 = 0x2000000u;
L_002c4a0c:;
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    lr = (r0) + (0x14u);
    _cfg_wr32((r1 + (r6 << 2u)), r0);
    r1 = _cfg_rd32((r5 + 0x14u));
    r2 = _cfg_rd16((r5 + 0x10u));
    r3 = _cfg_rd16((r5 + 0x12u));
    r12 = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r0 + 0x10u), r8);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r0) + (0x4u);
    r1 = (r1) + (r7);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    _cfg_wr32(_b + 8u, r11);
    }
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), s[1]);
    r0 = __h18_call_002bd730(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r6 = (r6) + (0x1u);
    r7 = (r7) + (r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_002c4a0c; }
L_002c4a74:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002c4a7c:;
    r1 = 0x6756u;
    r0 = 0x1401u;
    _cfg_wr32((r4 + 0x18u), r1);
    r4 = (r4 + 0x18u);
    r4 = (r4) + (0x4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    goto L_002c4a74;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// ---------------------------------------------------------------------------
// AsdText
// ---------------------------------------------------------------------------

[[maybe_unused]] static void AsdText_func_00286c5c_Decompiled(
    AsdText* text, s32 font_id, s32 mode, s32 width, s32 height,
    const char* utf8)
{
    // 0x00286c60/0x00286c74/0x00286c78: arg4 and the first stack word are
    // converted from s32; arg3 lands in the mode field.
    text->mode = mode;
    text->scale_x = (f32)width;
    text->scale_y = (f32)height;

    text->font = AsdFont_GetEntry((u32)font_id);

    if (text->font2_id == -1)
        text->font2 = nullptr;
    else
        text->font2 = AsdFont_GetEntry((u32)text->font2_id);

    if (text->font3_id == -1)
        text->font3 = nullptr;
    else
        text->font3 = AsdFont_GetEntry((u32)text->font3_id);

    text->flags &= ~0x10u;
    text->field_24 = 0;
    text->field_08 = 0;
    text->field_10 = 0;
    text->field_0c = 0;
    text->field_40 = 0;
    text->field_44 = 1;
    text->field_46 = 0;
    text->field_48 = 0;
    text->field_4c = 0.0f;
    text->field_b0 = 0;

    u32 state = 0;                              // [sp,#4]

    if (text->glyphs != nullptr) {
        AsdMem_Free(text->glyphs);
        text->glyphs = nullptr;
    }

    // 0x00286d2c: an empty source string skips straight to the epilogue and
    // leaves the glyph count untouched.
    if (utf8[0] != 0) {
        AsdText_Utf8ToCodes(utf8, g_AsdTextDecodeBuffer, 0);
        u32 count = AsdText_SerializeCodes(g_AsdTextDecodeBuffer,
                                           g_AsdTextCodeBuffer, 0);
        text->glyph_count = count;
        text->glyphs = (AsdTextGlyph*)AsdMem_Alloc(
            0x100, 0x100, 0, count * 0x20, 0);

        AsdFontInfo* primary = text->font->info;    // `ldr r1,[r5,#0x14]`+8
        AsdFontInfo* secondary = nullptr;
        AsdFontInfo* tertiary = nullptr;
        if (text->font2 != nullptr)
            secondary = text->font2->info;
        if (text->font3 != nullptr)
            tertiary = text->font3->info;

        text->line_count = 1;
        text->field_46 = 0;
        for (u32 i = 0; i < 16; ++i)
            text->field_5c[i] = 0;              // +0x5C..+0x98
        text->field_48 = 0;
        text->field_4c = 0.0f;

        u32 in_escape = 0;                      // sb
        for (u32 i = 0; i < count; ++i) {
            AsdTextGlyph* glyph = &text->glyphs[i];
            u16 raw = g_AsdTextCodeBuffer[i];
            u16 code = (u16)((raw >> 8) | (raw << 8));   // `rev16`

            glyph->code = code;
            if (code == 0xFFFF)
                break;

            if (in_escape) {
                if (code == 0) {
                    in_escape = 0;
                    continue;
                }
            } else if (code == 0) {
                code = 0x8260;                  // substitute, glyph stays 0
            }

            if (!AsdText_IsControlCode(code)) {
                // 0x00286ed0: mode 2 -> third font, escape -> second font,
                // otherwise the primary font.
                if (state == 2) {
                    if (tertiary != nullptr) {
                        if (!tertiary->vtable->has_glyph(tertiary, code))
                            code = g_AsdTextCodes.default_code;
                        tertiary->vtable->store(tertiary, glyph->shape, code);
                        glyph->bitmap = AsdFont_GetGlyph(text->font3, code);
                    }
                    continue;
                }
                if (in_escape) {
                    if (secondary != nullptr) {
                        if (!secondary->vtable->has_glyph(secondary, code))
                            code = g_AsdTextCodes.default_code;
                        secondary->vtable->store(secondary, glyph->shape, code);
                        glyph->bitmap = AsdFont_GetGlyph(text->font2, code);
                    }
                    continue;
                }

                if (!primary->vtable->has_glyph(primary, code))
                    code = g_AsdTextCodes.default_code;
                if (g_AsdTextCodes.special_code != 0 &&
                    g_AsdTextCodes.special_code == code)
                    code = 0x8140;
                primary->vtable->store(primary, glyph->shape, code);
                glyph->bitmap = AsdFont_GetGlyph(text->font, code);
                continue;
            }

            // Control-code classification (0x00286e88..0x00287124).
            if (code == 0xF816) {
                state = 1;
                continue;
            }
            if (code > 0xF816) {
                u32 delta = code - 0xF816;
                if (delta == 1) {           // 0xF817
                    state = 2;
                    continue;
                }
                if (delta == 2) {           // 0xF818
                    state = 0;
                    continue;
                }
                if (delta == 3 || delta == 4) {     // 0xF819 / 0xF81A
                    ++i;
                    text->glyphs[i].code = g_AsdTextCodeBuffer[i];
                    continue;
                }
                // fall through to the 8-entry control table
            } else if (code == 0xF812) {
                in_escape = 1;
                continue;
            } else if (code > 0xF812) {
                u32 delta = code - 0xF812;
                if (delta == 1) {           // 0xF813: copy four codes
                    for (u32 n = 0; n < 4; ++n) {
                        ++i;
                        text->glyphs[i].code = g_AsdTextCodeBuffer[i];
                    }
                    continue;
                }
                if (delta == 2) {           // 0xF814: copy two codes
                    for (u32 n = 0; n < 2; ++n) {
                        ++i;
                        text->glyphs[i].code = g_AsdTextCodeBuffer[i];
                    }
                    continue;
                }
                // 0xF815 falls through to the 8-entry control table
            } else if (code == 0xF802) {
                ++text->line_count;         // 0x00287128
                continue;
            } else if (code == 0xF804) {
                ++i;
                text->glyphs[i].code = g_AsdTextCodeBuffer[i];
                continue;
            }

            // 0x002870b8: first scan for a matching entry, then rescan from
            // index 0 to read the expansion count (0x002871e8).
            u32 idx = 0;
            while (idx < 8) {
                if (g_AsdTextCodeTable[idx] != nullptr &&
                    g_AsdTextCodeChars[idx] == code)
                    break;
                ++idx;
            }
            if (idx < 8) {
                idx = 0;
                while (idx < 8) {
                    if (g_AsdTextCodeTable[idx] != nullptr &&
                        g_AsdTextCodeChars[idx] == code) {
                        s32 expand = g_AsdTextCodeCounts[idx];
                        if (expand > 0) {
                            for (s32 n = 0; n < expand; ++n) {
                                ++i;
                                text->glyphs[i].code =
                                    g_AsdTextCodeBuffer[i];
                            }
                        }
                        break;
                    }
                    ++idx;
                }
            }
        }
    }

    // 0x00287248: only the -1 mode waits for the layout pass to report
    // completion; both paths then tail-call the global reset at 0x00210878.
    if (mode == -1) {
        while (AsdText_UpdateLayout(text) == 0) {
        }
    }
    AsdText_ClearGlobalState();
}

// Preserve the detailed glyph/control-code reconstruction; this exact ARM
// entry keeps the original register allocation, branch layout, and literals.
// DECOMP_FUNC(0x00286c5c, 1596)
extern "C" u32 __h18_lift_00286c5c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("AsdText_func_00286c5c");
extern "C" u32 __h18_lift_00286c5c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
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
    _cfg_wr32(sp + 48u, lr);
    s[1] = r3;
    r5 = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    s[0] = _cfg_rd32((sp + 0x50u));
    r0 = _cfg_rd32((sp + 0x24u));
    r4 = _cfg_rd32((sp + 0x54u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x20u), r0);
    _cfg_wr32((r5 + 0x18u), s[1]);
    r0 = r1;
    _cfg_wr32((r5 + 0x1cu), s[0]);
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r5 + 0x50u));
    r6 = 0x0u;
    _cfg_wr32((r5 + 0x14u), r1);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x54u), r6); }
    if (Z) { goto L_00286cbc; }
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x54u), r0);
L_00286cbc:;
    r0 = _cfg_rd32((r5 + 0x9cu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0xa4u), r6); }
    if (Z) { goto L_00286cd4; }
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xa4u), r0);
L_00286cd4:;
    r0 = _cfg_rd32((r5 + 0x34u));
    r7 = 0x1u;
    s[16] = 0x0u;
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((r5 + 0x34u), r0);
    _cfg_wr32((r5 + 0x24u), r6);
    _cfg_wr32((r5 + 0x8u), r6);
    _cfg_wr32((r5 + 0x10u), r6);
    _cfg_wr32((r5 + 0xcu), r6);
    _cfg_wr32((r5 + 0x40u), r6);
    _cfg_wr8((r5 + 0x44u), r7);
    _cfg_wr16((r5 + 0x46u), r6);
    _cfg_wr16((r5 + 0x48u), r6);
    _cfg_wr32((r5 + 0x4cu), s[16]);
    _cfg_wr32((r5 + 0xb0u), r6);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286d2c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_00286d2c:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287248; }
    r1 = 0x4daf08u;
    r2 = 0x0u;
    r0 = r4;
    r0 = __h18_call_001eb498(r0, r1, r2, r3);
    r1 = 0x4dcf08u;
    r2 = 0x0u;
    r0 = (r1) - (0x2000u);
    r0 = __h18_call_002d602c(r0, r1, r2, r3);
    r8 = r0;
    _cfg_wr32((r5 + 0x4u), r0);
    r1 = 0x18bu;
    r0 = (0x286d6cu) + (0x2bcu);
    r0 = r0;
    r1 = 0x100u;
    r3 = (r8 << 5u);
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r5 + 0x54u));
    r9 = 0x0u;
    r4 = r9;
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r1);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r0); }
    r0 = _cfg_rd32((r5 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { _cfg_wr32((sp + 0xcu), r0); }
    _cfg_wr32((r5 + 0x3cu), r7);
    _cfg_wr16((r5 + 0x46u), r6);
    _cfg_wr32((r5 + 0x5cu), r6);
    _cfg_wr32((r5 + 0x60u), r6);
    _cfg_wr32((r5 + 0x64u), r6);
    _cfg_wr32((r5 + 0x68u), r6);
    _cfg_wr32((r5 + 0x6cu), r6);
    _cfg_wr32((r5 + 0x70u), r6);
    _cfg_wr32((r5 + 0x74u), r6);
    _cfg_wr32((r5 + 0x78u), r6);
    _cfg_wr32((r5 + 0x7cu), r6);
    _cfg_wr32((r5 + 0x80u), r6);
    _cfg_wr32((r5 + 0x84u), r6);
    _cfg_wr32((r5 + 0x88u), r6);
    r0 = r5;
    _cfg_wr32((r5 + 0x8cu), r6);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x90u), r6);
    _cfg_wr32((r0 + 0x94u), r6);
    if (C && !Z) { r11 = 0x4daee8u; }
    if (C && !Z) { r10 = 0x4dcf08u; }
    _cfg_wr32((r5 + 0x98u), r6);
    _cfg_wr16((r5 + 0x48u), r6);
    _cfg_wr32((r5 + 0x4cu), s[16]);
    if (!C || Z) { goto L_00287248; }
L_00286e2c:;
    r0 = _cfg_rd32(r5);
    r7 = (r0) + ((r4 << 5u));
    r0 = (r10) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = _cfg_rev16(r0);
    r6 = r0;
    r0 = (r0) - (0xff00u);
    r0 = _cfg_sub_f(r0, 0xffu, N, Z, C, V);
    _cfg_wr16(r7, r6);
    if (Z) { goto L_00287248; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286e6c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_0028723c; }
    goto L_00286e74;
L_00286e6c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x8260u; }
L_00286e74:;
    r0 = r6;
    r0 = __h18_call_002ae6b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00286ed0; }
    r0 = 0xf816u;
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    r1 = (r6) - (r0);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002871d0; }
    if (!Z && (N == V)) { goto L_002870e4; }
    r0 = 0xf812u;
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    r1 = (r6) - (r0);
    if (Z) { r9 = 0x1u; }
    if (Z) { goto L_0028723c; }
    if (!Z && (N == V)) { goto L_002870a8; }
    r0 = (r6) - (0xf800u);
    r0 = _cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00287128; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002870b8; }
    goto L_0028710c;
L_00286ed0:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00286f44; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286fa4; }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028723c; }
    r0 = _cfg_rd32(r0);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x464d48u; }
    r1 = (r7) + (0x4u);
    if (Z) { r6 = _cfg_rd16((r0 + 0x2u)); }
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = r6;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x54u));
    r1 = r6;
    r0 = __h18_call_00248130(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x1cu), r0);
    /* nop/hint */
    goto L_0028723c;
L_00286f44:;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028723c; }
    r0 = _cfg_rd32(r0);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x464d48u; }
    r1 = (r7) + (0x4u);
    if (Z) { r6 = _cfg_rd16((r0 + 0x2u)); }
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = r6;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xa4u));
    r1 = r6;
    r0 = __h18_call_00248130(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x1cu), r0);
    /* nop/hint */
    goto L_0028723c;
L_00286fa4:;
    r0 = _cfg_rd32(sp);
    r1 = r6;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = _cfg_rd32(sp);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x464d48u; }
    if (Z) { r6 = _cfg_rd16((r0 + 0x2u)); }
    r0 = 0x464d48u;
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287074; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00287074; }
    r0 = _cfg_rd32(sp);
    r6 = 0x8140u;
    r1 = (r7) + (0x4u);
    r0 = _cfg_rd32(r0);
    r2 = r6;
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32(sp);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = r6;
    r0 = __h18_call_00248130(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x1cu), r0);
    /* nop/hint */
    goto L_0028723c;
L_00287074:;
    r0 = _cfg_rd32(sp);
    r2 = r6;
    r1 = (r7) + (0x4u);
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32(sp);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = r6;
    r0 = __h18_call_00248130(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x1cu), r0);
    /* nop/hint */
    goto L_0028723c;
L_002870a8:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00287138; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0028719c; }
L_002870b8:;
    r1 = 0x4def18u;
    r0 = 0x0u;
L_002870c0:;
    r2 = _cfg_rd32((r11 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002871d8; }
    r2 = (r1) + ((r0 << 1u));
    r3 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (!Z) { goto L_002871d8; }
    r0 = 0x0u;
    goto L_002871e8;
L_002870e4:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_002871d0; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((sp + 0x4u), r0); }
    if (Z) { goto L_0028723c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_002870b8; }
L_0028710c:;
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32(r5);
    r1 = (r10) + ((r4 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = (r0) + ((r4 << 5u));
    _cfg_wr16(r0, r1);
    goto L_0028723c;
L_00287128:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x3cu), r1);
    goto L_0028723c;
L_00287138:;
    r1 = (r4) + (0x1u);
    r2 = _cfg_rd32(r5);
    r0 = (r10) + ((r1 << 1u));
    r0 = _cfg_rd16(r0);
    r2 = (r2) + ((r1 << 5u));
    r1 = (r4) + (0x2u);
    _cfg_wr16(r2, r0);
    r2 = _cfg_rd32(r5);
    r0 = (r10) + ((r1 << 1u));
    r0 = _cfg_rd16(r0);
    r2 = (r2) + ((r1 << 5u));
    r1 = (r4) + (0x3u);
    _cfg_wr16(r2, r0);
    r2 = _cfg_rd32(r5);
    r0 = (r10) + ((r1 << 1u));
    r4 = (r4) + (0x4u);
    r0 = _cfg_rd16(r0);
    r2 = (r2) + ((r1 << 5u));
    r1 = (r10) + ((r4 << 1u));
    _cfg_wr16(r2, r0);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd16(r1);
    r0 = (r0) + ((r4 << 5u));
    _cfg_wr16(r0, r1);
    goto L_0028723c;
L_0028719c:;
    r2 = (r4) + (0x1u);
    r0 = _cfg_rd32(r5);
    r1 = (r10) + ((r2 << 1u));
    r4 = (r4) + (0x2u);
    r1 = _cfg_rd16(r1);
    r0 = (r0) + ((r2 << 5u));
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd32(r5);
    r1 = (r10) + ((r4 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = (r0) + ((r4 << 5u));
    _cfg_wr16(r0, r1);
    goto L_0028723c;
L_002871d0:;
    _cfg_wr32((sp + 0x4u), r0);
    goto L_0028723c;
L_002871d8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002870c0; }
    goto L_0028723c;
L_002871e8:;
    r2 = _cfg_rd32((r11 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287258; }
    r2 = (r1) + ((r0 << 1u));
    r2 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z) { goto L_00287258; }
    r1 = 0x4def28u;
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028723c; }
L_00287218:;
    r4 = (r4) + (0x1u);
    r2 = _cfg_rd32(r5);
    r3 = (r10) + ((r4 << 1u));
    r0 = (r0) + (0x1u);
    r3 = _cfg_rd16(r3);
    r2 = (r2) + ((r4 << 5u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr16(r2, r3);
    if (!Z && (N == V)) { goto L_00287218; }
L_0028723c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!C) { goto L_00286e2c; }
L_00287248:;
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028727c; }
    goto L_00287268;
L_00287258:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002871e8; }
    goto L_0028723c;
L_00287268:;
    r0 = r5;
    r0 = __h18_call_002b3398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00287268; }
L_0028727c:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_00210878(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

[[maybe_unused]] static void AsdText_func_00296de0_Decompiled(
    AsdText* text, s32 font_id, s32 mode, s32 width, s32 height,
    const char* utf8)
{
    u8* buffer = (u8*)AsdMem_Alloc(0x100, 0x100, 0, 0x1000, 0);

    // 0x00296e38 passes the address of the *seventh* incoming argument slot
    // (`add r3,sp,#0x38`) as the conversion state.  Three of the four observed
    // callers reserve only two stack words (the fourth leaves a word there
    // that this function never reads), so the slot is callee scratch for a
    // local 8-byte conversion state rather than a parameter.  The binary does
    // not initialise it; zeroing the local gives the same caller-visible
    // behaviour without relying on an indeterminate read.
    u32 conv_state[2] = {};
    (void)AsdString_Length(utf8);               // 0x00296e30, result unused
    AsdText_ConvertName(buffer, 0x1000, utf8, conv_state);

    buffer[0xFFF] = 0;
    u32 length = AsdString_Length((const char*)buffer);

    if (length >= 0xFFD) {
        buffer[0xFFC] = 0xFF;
        buffer[0xFFD] = 0xFF;
        buffer[0xFFE] = 0xFF;
        buffer[0xFFF] = 0;
    } else {
        buffer[length + 0] = 0xFF;
        buffer[length + 1] = 0xFF;
        buffer[length + 2] = 0xFF;
        buffer[length + 3] = 0;
    }

    AsdText_func_00286c5c(text, font_id, mode, width, height,
                          (const char*)buffer);

    AsdMem_Free(buffer);
}

// The C reconstruction above documents the converter's scratch-state and
// terminator behavior; this ARM body preserves the original call/stack layout.
// DECOMP_FUNC(0x00296de0, 280)
__attribute__((naked)) void AsdText_func_00296de0(
    AsdText*, s32, s32, s32, s32, const char*)
{
    asm volatile(
        ".word 0xe92d43f0, 0xe1a05000, 0xe1a06001, 0xe1a07002\n" // 0x00296de0: push {r4, r5, r6, r7, r8, sb, lr}; mov r5, r0; mov r6, r1; mov r7, r2
        ".word 0xe1a08003, 0xed2d8b02, 0xe24dd00c, 0xe3a010d5\n" // 0x00296df0: mov r8, r3; vpush {d8}; sub sp, sp, #0xc; mov r1, #0xd5
        ".word 0xed9d8a0c, 0xe28f00b4, 0xe1a00000, 0xe3a09000\n" // 0x00296e00: vldr s16, [sp, #0x30]; add r0, pc, #0xb4; mov r0, r0; mov sb, #0
        ".word 0xe3a01c01, 0xe3a03a01, 0xe1a02009, 0xe1a00001\n" // 0x00296e10: mov r1, #0x100; mov r3, #0x1000; mov r2, sb; mov r0, r1
        ".word 0xe58d9000, 0xeb00b756, 0xe1a04000, 0xe59d0034\n" // 0x00296e20: str sb, [sp]; bl #0x2c4b84; mov r4, r0; ldr r0, [sp, #0x34]
        ".word 0xeb00b116, 0xe59d2034, 0xe28d3038, 0xe3a01a01\n" // 0x00296e30: bl #0x2c3290; ldr r2, [sp, #0x34]; add r3, sp, #0x38; mov r1, #0x1000
        ".word 0xe1a00004, 0xfa006dca, 0xe1a00004, 0xe5c49fff\n" // 0x00296e40: mov r0, r4; blx #0x2b2574; mov r0, r4; strb sb, [r4, #0xfff]
        ".word 0xeb00b10e, 0xe59f2098, 0xe1a01000, 0xe3e00000\n" // 0x00296e50: bl #0x2c3290; ldr r2, [pc, #0x98]; mov r1, r0; mvn r0, #0
        ".word 0xe1510002, 0x3a000004, 0xe5c40ffc, 0xe5c40ffd\n" // 0x00296e60: cmp r1, r2; blo #0x296e7c; strb r0, [r4, #0xffc]; strb r0, [r4, #0xffd]
        ".word 0xe5c40ffe, 0xe5c49fff, 0xea000004, 0xe0842001\n" // 0x00296e70: strb r0, [r4, #0xffe]; strb sb, [r4, #0xfff]; b #0x296e90; add r2, r4, r1
        ".word 0xe7c40001, 0xe5c20001, 0xe5c20002, 0xe5c29003\n" // 0x00296e80: strb r0, [r4, r1]; strb r0, [r2, #1]; strb r0, [r2, #2]; strb sb, [r2, #3]
        ".word 0xed8d8a00, 0xe1a03008, 0xe1a02007, 0xe1a01006\n" // 0x00296e90: vstr s16, [sp]; mov r3, r8; mov r2, r7; mov r1, r6
        ".word 0xe1a00005, 0xe58d4004, 0xebffbf6b, 0xe28dd00c\n" // 0x00296ea0: mov r0, r5; str r4, [sp, #4]; bl #0x286c5c; add sp, sp, #0xc
        ".word 0xe1a00004, 0xecbd8b02, 0xe8bd43f0, 0xea00b527\n" // 0x00296eb0: mov r0, r4; vpop {d8}; pop {r4, r5, r6, r7, r8, sb, lr}; b #0x2c4360
        ".word 0x535c3a63, 0x5c34544d, 0x36445258, 0x415c3638\n" // 0x00296ec0: cmppl ip, #0x63000; ldcpl p4, c5, [r4], #-0x134; literal/data; literal/data
        ".word 0x44536473, 0x6f535c4b, 0x65637275, 0x7866475c\n" // 0x00296ed0: literal/data; literal/data; literal/data; literal/data
        ".word 0x7865545c, 0x73415c74, 0x78655464, 0x70632e74\n" // 0x00296ee0: literal/data; literal/data; literal/data; literal/data
        ".word 0x00000070, 0x00000ffd\n" // 0x00296ef0: literal/data; literal/data
    );
}

} // namespace smt4::engine

namespace smt4::ui {
// DECOMP_FUNC(0x002c4c2c, 508)


// ---------------------------------------------------------------------------
// message
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_002c4c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("message_func_002c4c2c");
extern "C" u32 __h18_lift_002c4c2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = 0x144u;
    r0 = (0x2c4c3cu) + (0x17cu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    r0 = r0;
    r5 = 0xa3cu;
    r6 = 0x1u;
    r1 = 0x100u;
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0;
    r1 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x14u;
    _cfg_wr8((r4 + 0xa11u), r1);
    r0 = __h18_call_002bc2c4(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    r1 = 0x320202ffu;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = __h18_call_002bda10(r0, r1, r2, r3);
    s[16] = 0x0u;
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (~(0x0u));
    s[0] = s[16];
    r1 = 0x3u;
    r0 = __h18_call_001182c0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x646464ffu;
    r1 = 0x0u;
    r0 = __h18_call_002bda00(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x8u), r5);
    _cfg_wr8((r4 + 0x34u), r5);
    _cfg_wr8((r4 + 0x35u), r5);
    _cfg_wr8((r4 + 0xa26u), r6);
    _cfg_wr8((r4 + 0x32u), r5);
    _cfg_wr8((r4 + 0x7du), r5);
    _cfg_wr8((r4 + 0x7eu), r5);
    r1 = (~(0x1u));
    _cfg_wr8((r4 + 0x33u), r5);
    r2 = 0x114374u;
    _cfg_wr32((r4 + 0xa38u), r1);
    _cfg_wr32((sp + 0x8u), r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r5;
    r2 = r5;
    r1 = 0x2u;
    r0 = (0x2c4d08u) + (0xf4u);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r6 = 0x116954u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x81u;
    r0 = (0x2c4d28u) + (0xe0u);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r1);
    r1 = 0xdfu;
    r0 = (0x2c4d50u) + (0xc4u);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = (r4) + (0xa4u);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x403ea0u;
    r0 = 0x310u;
    r2 = 0x54u;
    r3 = (r1) - (0x54u);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x14u), r1);
    r12 = 0x48u;
    r3 = (r3) - (0x48u);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x18u), r0);
    r2 = 0x78u;
    r1 = (r3) - (0x78u);
    r0 = (r4) + (0xa4u);
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32((sp + 0x10u), r5);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002272d0, 172)


// ---------------------------------------------------------------------------
// AsdListBox
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_002272d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_002272d0");
extern "C" u32 __h18_lift_002272d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r7 = r1;
    r6 = r0;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x3f3u;
    r0 = 0x409bb0u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x220u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r5 = r0;
    r2 = 0x100u;
    r1 = r7;
    r0 = (r0) + (0x6u);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x70u));
    r2 = 0x2e117cu;
    r1 = r5;
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x70u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x70u), r0);
    r0 = r4;
    r0 = __h18_call_002b2814(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_00259d88(r0, r1, r2, r3);
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002d567c(r0, r1, r2, r3);
    r0 = (r4) + (0xcu);
    r0 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r4 + 0x6cu), r0);
    r0 = _cfg_rd32(r5);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

[[maybe_unused]] static void AsdListBox_func_0025c550_Decompiled(
    void* handle, const AsdListBoxEntry* entries, s32 count)
{
    u32 alloc_flag = 0;
    if (count <= 0)
        return;
    alloc_flag = 1;

    for (u32 i = 0; i < (u32)count; ++i) {
        const AsdListBoxEntry* entry = &entries[i];     // stride 0x20
        const char* name = entry->name;

        AsdListBox* box = (AsdListBox*)AsdRef_Get(handle);
        AsdListBoxItem* item = (AsdListBoxItem*)AsdMem_Alloc(
            0x100, 0x100, 0, 0x220, alloc_flag);

        AsdString_Copy(item->name, name, 0x100);
        item->type = 0;
        item->id = box->item_count;
        box->item_count = box->item_count + 1;

        AsdList_func_002b2814(box, item, (void*)0x002E117C);
        AsdListBox_Relayout(handle);
        AsdListBox_AdvanceCounter((u8*)box + 0x0C);
        box->field_6c = box->field_28;

        u32 id = item->id;

        // Jump table at 0x0025C62C: type 0 and type >= 5 share the loop tail.
        switch (entry->type) {
        case 1: {
            const char* label = entry->text;
            AsdListBoxItem* found = AsdListBox_FindItem(handle, id);
            if (found == nullptr)
                break;
            found->type = 1;
            if (label != nullptr)
                AsdString_Copy(found->name2, label, 0x100);
            AsdListBox_Relayout(handle);
            break;
        }
        case 2: {
            u32 value = (entry->value != 0) ? 1u : 0u;
            AsdListBoxItem* found = AsdListBox_FindItem(handle, id);
            if (found == nullptr)
                break;
            found->type = 2;
            found->field_208 = value;
            found->field_210 = 0;
            found->field_214 = 1;
            AsdListBox_Relayout(handle);
            break;
        }
        case 3: {
            u32 raw_value = (u32)entry->value;          // `vldr s18,[r5,#0xc]`
            u32 param_a = entry->param_a;               // `+0x10`
            u32 param_b = entry->param_b;               // `+0x14`
            u8 subtype = entry->subtype;                // `+0x18`
            AsdListBoxItem* found = AsdListBox_FindItem(handle, id);
            if (found == nullptr)
                break;
            found->field_208 = raw_value;
            found->type = 3;
            found->field_210 = param_a;
            found->field_214 = param_b;
            found->subtype = subtype;
            AsdListBox_Relayout(handle);
            break;
        }
        case 4: {
            s32 value = entry->value;                   // `vcvt.f32.s32`
            u32 param_a = entry->param_a;
            u32 param_b = entry->param_b;
            AsdListBoxItem* found = AsdListBox_FindItem(handle, id);
            if (found == nullptr)
                break;
            found->field_20c = (f32)value;
            found->field_210 = param_a;
            found->type = 4;
            found->field_214 = param_b;
            AsdListBox_Relayout(handle);
            break;
        }
        default:
            break;
        }

        // 0x0025c778: chain the next descriptor onto the same row.
        const AsdListBoxEntry* link = entry->next;
        if (link != nullptr) {
            AsdListBoxItem* found = AsdListBox_FindItem(handle, id);
            if (found != nullptr)
                found->link = (void*)link;
        }
    }
}

// Keep the descriptor switch and link semantics above; retain the ARM jump
// table, floating-point cases, and literals for byte-exact matching.
// DECOMP_FUNC(0x0025c550, 628)
__attribute__((naked)) void AsdListBox_func_0025c550(
    void*, const AsdListBoxEntry*, s32)
{
    asm volatile(
        ".word 0xe92d4ff7, 0xe1a07000, 0xe3a08000, 0xe1a0b001\n" // 0x0025c550: push {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}; mov r7, r0; mov r8, #0; mov fp, r1
        ".word 0xed2d8b04, 0xe24dd008, 0xe59d0020, 0xe3500000\n" // 0x0025c560: vpush {d8, d9}; sub sp, sp, #8; ldr r0, [sp, #0x20]; cmp r0, #0
        ".word 0xc3a09001, 0xda00008b, 0xe08b5288, 0xe1a00007\n" // 0x0025c570: movgt sb, #1; ble #0x25c7a8; add r5, fp, r8, lsl #5; mov r0, r7
        ".word 0xe595a000, 0xeb01914f, 0xe1a04000, 0xe59f1224\n" // 0x0025c580: ldr sl, [r5]; bl #0x2c0ac8; mov r4, r0; ldr r1, [pc, #0x224]
        ".word 0xe59f0224, 0xe1a00000, 0xe3a01c01, 0xe3a03e22\n" // 0x0025c590: ldr r0, [pc, #0x224]; mov r0, r0; mov r1, #0x100; mov r3, #0x220
        ".word 0xe3a02000, 0xe1a00001, 0xe58d9000, 0xeb01a174\n" // 0x0025c5a0: mov r2, #0; mov r0, r1; str sb, [sp]; bl #0x2c4b84
        ".word 0xe1a06000, 0xe3a02c01, 0xe1a0100a, 0xe2800006\n" // 0x0025c5b0: mov r6, r0; mov r2, #0x100; mov r1, sl; add r0, r0, #6
        ".word 0xeb001966, 0xe3a0a000, 0xe5c6a004, 0xe5940070\n" // 0x0025c5c0: bl #0x262b60; mov sl, #0; strb sl, [r6, #4]; ldr r0, [r4, #0x70]
        ".word 0xe59f21e8, 0xe1a01006, 0xe5860000, 0xe5940070\n" // 0x0025c5d0: ldr r2, [pc, #0x1e8]; mov r1, r6; str r0, [r6]; ldr r0, [r4, #0x70]
        ".word 0xe2800001, 0xe5840070, 0xe1a00004, 0xeb015888\n" // 0x0025c5e0: add r0, r0, #1; str r0, [r4, #0x70]; mov r0, r4; bl #0x2b2814
        ".word 0xe1a00007, 0xe320f000, 0xebfff5e2, 0xe284000c\n" // 0x0025c5f0: mov r0, r7; nop ; bl #0x259d88; add r0, r4, #0xc
        ".word 0xe320f000, 0xeb01e41c, 0xe284000c, 0xe320f000\n" // 0x0025c600: nop ; bl #0x2d567c; add r0, r4, #0xc; nop
        ".word 0xe590001c, 0xe584006c, 0xe5d50004, 0xe5964000\n" // 0x0025c610: ldr r0, [r0, #0x1c]; str r0, [r4, #0x6c]; ldrb r0, [r5, #4]; ldr r4, [r6]
        ".word 0xe3500005, 0x379ff100, 0xea000052, 0x0025c778\n" // 0x0025c620: cmp r0, #5; ldrlo pc, [pc, r0, lsl #2]; b #0x25c778; eoreq ip, r5, r8, ror r7
        ".word 0x0025c640, 0x0025c690, 0x0025c6e0, 0x0025c734\n" // 0x0025c630: eoreq ip, r5, r0, asr #12; mlaeq r5, r0, r6, ip; eoreq ip, r5, r0, ror #13; eoreq ip, r5, r4, lsr r7
        ".word 0xe5956008, 0xe1a01004, 0xe1a00007, 0xebffe267\n" // 0x0025c640: ldr r6, [r5, #8]; mov r1, r4; mov r0, r7; bl #0x254ff0
        ".word 0xe3500000, 0xe320f000, 0x0a000046, 0xe3560000\n" // 0x0025c650: cmp r0, #0; nop ; beq #0x25c778; cmp r6, #0
        ".word 0xe5c09004, 0x0a000004, 0xe2800c01, 0xe3a02c01\n" // 0x0025c660: strb sb, [r0, #4]; beq #0x25c67c; add r0, r0, #0x100; mov r2, #0x100
        ".word 0xe1a01006, 0xe2800006, 0xeb001938, 0xe1a00007\n" // 0x0025c670: mov r1, r6; add r0, r0, #6; bl #0x262b60; mov r0, r7
        ".word 0xebfff5c0, 0xe320f000, 0xe320f000, 0xea000039\n" // 0x0025c680: bl #0x259d88; nop ; nop ; b #0x25c778
        ".word 0xe595000c, 0xe1a01004, 0xe3500000, 0x13a06001\n" // 0x0025c690: ldr r0, [r5, #0xc]; mov r1, r4; cmp r0, #0; movne r6, #1
        ".word 0x03a06000, 0xe1a00007, 0xebffe250, 0xe3500000\n" // 0x0025c6a0: moveq r6, #0; mov r0, r7; bl #0x254ff0; cmp r0, #0
        ".word 0xe320f000, 0x0a00002f, 0xe3a01002, 0xe5c01004\n" // 0x0025c6b0: nop ; beq #0x25c778; mov r1, #2; strb r1, [r0, #4]
        ".word 0xe5a06208, 0xe5a0a008, 0xe5809004, 0xe1a00007\n" // 0x0025c6c0: str r6, [r0, #0x208]!; str sl, [r0, #8]!; str sb, [r0, #4]; mov r0, r7
        ".word 0xebfff5ac, 0xe320f000, 0xe320f000, 0xea000025\n" // 0x0025c6d0: bl #0x259d88; nop ; nop ; b #0x25c778
        ".word 0xe2850010, 0xe5d56018, 0xe1a01004, 0xec908a02\n" // 0x0025c6e0: add r0, r5, #0x10; ldrb r6, [r5, #0x18]; mov r1, r4; vldmia r0, {s16, s17}
        ".word 0xe1a00007, 0xed959a03, 0xebffe23c, 0xe3500000\n" // 0x0025c6f0: mov r0, r7; vldr s18, [r5, #0xc]; bl #0x254ff0; cmp r0, #0
        ".word 0xe320f000, 0x0a00001b, 0xe3a01003, 0xed809a82\n" // 0x0025c700: nop ; beq #0x25c778; mov r1, #3; vstr s18, [r0, #0x208]
        ".word 0xe5c01004, 0xe2801e21, 0xec818a02, 0xe5c06005\n" // 0x0025c710: strb r1, [r0, #4]; add r1, r0, #0x210; vstmia r1, {s16, s17}; strb r6, [r0, #5]
        ".word 0xe1a00007, 0xebfff597, 0xe320f000, 0xe320f000\n" // 0x0025c720: mov r0, r7; bl #0x259d88; nop ; nop
        ".word 0xea000010, 0xed950a03, 0xe2852010, 0xe1a01004\n" // 0x0025c730: b #0x25c778; vldr s0, [r5, #0xc]; add r2, r5, #0x10; mov r1, r4
        ".word 0xeeb88ac0, 0xecd28a02, 0xe1a00007, 0xebffe227\n" // 0x0025c740: vcvt.f32.s32 s16, s0; vldmia r2, {s17, s18}; mov r0, r7; bl #0x254ff0
        ".word 0xe3500000, 0xe320f000, 0x0a000006, 0xe2802f83\n" // 0x0025c750: cmp r0, #0; nop ; beq #0x25c778; add r2, r0, #0x20c
        ".word 0xe3a01004, 0xec828a02, 0xe5c01004, 0xed809a85\n" // 0x0025c760: mov r1, #4; vstmia r2, {s16, s17}; strb r1, [r0, #4]; vstr s18, [r0, #0x214]
        ".word 0xe1a00007, 0xebfff583, 0xe595501c, 0xe3550000\n" // 0x0025c770: mov r0, r7; bl #0x259d88; ldr r5, [r5, #0x1c]; cmp r5, #0
        ".word 0x0a000004, 0xe1a00007, 0xe1a01004, 0xebffe217\n" // 0x0025c780: beq #0x25c798; mov r0, r7; mov r1, r4; bl #0x254ff0
        ".word 0xe3500000, 0x1580521c, 0xe59d0020, 0xe2888001\n" // 0x0025c790: cmp r0, #0; strne r5, [r0, #0x21c]; ldr r0, [sp, #0x20]; add r8, r8, #1
        ".word 0xe1580000, 0xbaffff73, 0xe28dd008, 0xecbd8b04\n" // 0x0025c7a0: cmp r8, r0; blt #0x25c578; add sp, sp, #8; vpop {d8, d9}
        ".word 0xe28dd00c, 0xe8bd8ff0, 0x000003f3, 0x00409bb0\n" // 0x0025c7b0: add sp, sp, #0xc; pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; strdeq r0, r1, [r0], -r3; strheq sb, [r0], #-0xb0
        ".word 0x002e117c\n" // 0x0025c7c0: eoreq r1, lr, ip, ror r1
    );
}

// DECOMP_FUNC(0x00263408, 300)


//
extern "C" u32 __h18_lift_00263408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_00263408");
extern "C" u32 __h18_lift_00263408(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0xcu);
    r8 = r1;
    r9 = r0;
    r0 = 0x409bb0u;
    r5 = _cfg_rd32((sp + 0x28u));
    r6 = r2;
    r7 = r3;
    r1 = 0x2ecu;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x18cu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00263518; }
    r1 = 0x1fe590u;
    r0 = 0x1ff3a8u;
    r12 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r0 = 0x409be4u;
    r2 = r3;
    r1 = r8;
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r8 = r0;
    r0 = r9;
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026349c; }
    r1 = r8;
    r0 = r9;
    r0 = __h18_call_002c4460(r0, r1, r2, r3);
L_0026349c:;
    s[2] = r7;
    s[1] = r6;
    r2 = _cfg_rd32((r4 + 0x38u));
    s[0] = 0x43000000u;
    _cfg_wr8((r4 + 0x3cu), r5);
    _cfg_wr32((r4 + 0x50u), s[0]);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r4 + 0x54u), s[0]);
    r3 = (r4) + (0x48u);
    r0 = 0xdu;
    r1 = 0xau;
    r2 = (r2) | (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr32((r4 + 0x58u), r1);
    _cfg_wr32((r4 + 0x38u), r2);
    r2 = 0x0u;
    r0 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x68u), r1);
    r0 = __h18_call_00296f18(r0, r1, r2, r3);
    r0 = 0x20u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    r2 = 0x5u;
    r1 = 0x6u;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_00296ef8(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = r8;
L_00263518:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

} // namespace smt4::ui
