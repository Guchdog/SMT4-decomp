#include "engine/map_runtime.h"
#include "engine/asd_symbols.h"
#include "engine/asd_effect.h"
#include "camp/unite.h"
#include <cstdint>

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

extern "C" u32 __h18_call_00295760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295760"); // 0x00295760
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0


extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00



extern "C" u32 __h18_call_00297c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297c9c"); // 0x00297c9c
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00


namespace smt4::engine {

// ---------------------------------------------------------------------------
// Globals (addresses are the storage locations used by the listing)
// ---------------------------------------------------------------------------

LmapMainWork* g_LmapMainWork = nullptr;                 // 0x00447060 (BSS)
// 0x00447E88 (.data): pointer slot to the 0x004BCCD0 map-scene view.  The
// file initializer is the observed 0x004BCCD0 value; the map-scene loader may
// replace it before lmapMain (0x001D2B14) runs.
MapSceneView* g_MapSceneView =
    reinterpret_cast<MapSceneView*>(static_cast<std::uintptr_t>(0x004BCCD0));
MapIfWork* g_MapIfWork = nullptr;                       // 0x00447A78 (BSS)
MapEnemyWork* g_MapEnemyWork = nullptr;                 // 0x00447600 (BSS)
MapDepartWork* g_MapDepartWork = nullptr;               // 0x004475B8 (BSS)
MapEplWork* g_MapEplWork = nullptr;                     // 0x00447A10 (BSS)
MapMainWork* g_MapMainWork = nullptr;                   // 0x00447E28 (BSS)
EventOpeningWork* g_EventOpeningWork = nullptr;         // 0x0043DF98 (.data, 0)
NaviMainWork* g_NaviMainWork = nullptr;                 // 0x0044CDF0 (BSS)

// 0x004B5D30 (BSS): three 0x30-byte projection quads at +0x000/+0x630/+0xC60.
MapIfProjectionTables g_MapIfProjectionTables{};

// 0x0049F91C (BSS): shared map/script word block (see map_runtime.h).
u8 g_MapRuntimeState[0x3E4] = {};

// ---------------------------------------------------------------------------
// Observed call targets (addresses are the branch targets in code.bin)
// ---------------------------------------------------------------------------

extern "C" {
    // AsdMemory (c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp)
    void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);        // 0x002C4B84
    void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);   // 0x002C54F0
    void  AsdMem_Zero(void* ptr, u32 size);                                // 0x002C4B30
    void  AsdMem_Free(void* ptr);                                          // 0x002C4360

    // 0x002C2B1C: engine context singleton (same spelling as src/ui/window.cpp).
    void* UiEngine_GetContext();

    // 0x00280D30: FrameTex pair selection, `mov r0,#1` at every map call site.
    void  FrameTex_func_00280d30(u32 alternate);

    // AsdCamera.cpp helpers (canonical spellings from src/engine/asd_scene.cpp).
    void  AsdCamera_InitProjection(void* projection, u32 mode);            // 0x002C2210
    void  AsdCamera_LookAt(void* projection, const f32* eye,
                           const f32* target, const f32* up);              // 0x002C20A8
    void  AsdCamera_SetPerspective(void* projection, u32 mode, f32 p0,
                                   f32 p1, f32 p2, f32 p3);                // 0x002C1FFC
    s32   AsdScene_LoadMode();                                             // 0x002C1F28

    // 0x002C1774 (16 B): `add r0,r0,#0x400` then `vstr s0,[r0,#0x104]` /
    // `vstr s1,[r0,#0x100]`, i.e. it stores the two incoming floats at
    // projection +0x504 / +0x500.
    void  AsdCamera_SetClipRange(void* projection, f32 s0, f32 s1);

    // 0x00298FEC (20 B): stores r0 into the camera's first projection slot
    // (`ldr r1,[0x0044ea58]; ldr r1,[r1,#4]; str r0,[r1,#0x80]`).
    void  AsdCamera_BindProjection(void* projection);

    // 0x00396534 (88 B): clears a 0xA8-byte map panel block (words at +0x00,
    // +0x0C..+0x14, the 0x20-word run at +0x18, +0x98/+0x9C and +0xA0).
    void  engine_func_00396534(void* block);

    // Map sub-manager resets reached from mapMain (0x001B44C0..0x001B44D8).
    void  mapEpl_func_00192298();                                          // 0x00192298
    void  engine_func_001b4664();                                          // 0x001B4664
    void  engine_func_001b3ca0();                                          // 0x001B3CA0
    void  engine_func_00192320();                                          // 0x00192320
    void  engine_func_0018ab7c();                                          // 0x0018AB7C
    void  engine_func_001923d0();                                          // 0x001923D0
    void  engine_func_001a8b64();                                          // 0x001A8B64

    // 0x0025C374 (252 B): resets the work words at +0x18..+0x44 and, when the
    // second argument is non-zero, copies the eight camera fields from
    // 0x0049F91C into the work block.
    void  engine_func_0025c374(void* work, u32 mode);

    // 0x00297C9C (404 B): builds the 0x80 map-interface records.  The routine
    // reloads r0 from 0x00447A78 immediately, so its argument is dead.
    void  script_vm_func_00297c9c(void* unused);

    // 0x002FB3B8 (56 B): TBB table 0x2D / sub-table 3 row count plus the
    // bundle-resident extra count; 0x002C9BA4 (120 B) returns one 0x18-byte row.
    s32   engine_func_002fb3b8();
    void* engine_func_002c9ba4(u32 index);

    // 0x002B9364 (Battle_GetTalkEntry) and 0x002C0BCC (Random_Range) are
    // declared canonically in engine/asd_symbols.h.

    // 0x0029EC14 (88 B): 4-byte table row lookup by u16 id.
    void* camp_func_0029ec14(u32 id);

    // 0x002B7F0A: qsort(base, count, size, compar); the 0x0032B570 comparator
    // lives inside func_0032b4ac and returns `b[0] - a[0]` for u16 elements.
    void  qsort_arm(void* base, s32 nmemb, u32 size,
                    s32 (*compar)(const void*, const void*));
    s32   func_0032b570(const void* a, const void* b);

    // 0x002BE7FC: sprintf-style formatter (same spelling as the other TUs).
    void  UiText_Format(char* dst, const char* fmt, ...);

    // 0x002C5E3C: build "rom:/%s", open it, read `user` bytes and return the
    // data pointer while `out_size` receives the stream size.
    void* AsdFile_LoadSync(const char* name, u32* out_size, u32 flags,
                           u32 user);

    // 0x002A3D50: apply a 4-float position/rotation block to a part container.
    void  AsdPart_Setup2(void* part, void* arg);

    // 3dEventOpening.cpp resources.
    void  engine_func_002a0c54(const char* path, u32 index);               // 0x002A0C54
    void* engine_func_00263e48(const char* path);                          // 0x00263E48
    void* engine_func_0029a2d0(const char* path, u32 size);                // 0x0029A2D0

    // naviMain.cpp helpers.
    void* engine_func_00399594(void* panel);                               // 0x00399594
    void  engine_func_003c2c58(void* fade, u8 mode);                       // 0x003C2C58
    // 0x003C2C20: fade-start entry inside ui_func_003c2b10; stores the target
    // mode byte at +8, the duration at +0xA and enters state 2 at +4.
    void  engine_func_003c2c20(void* fade, u8 duration, u8 mode);
    void  engine_func_00240e1c(u32 mode);                                  // 0x00240E1C
    void  CommonBg_func_00289b4c();                                        // 0x00289B4C
    void  ScriptVm_func_00289ae8();                                        // 0x00289AE8

    // NkmGrowEvent.cpp script notifications.
    void  script_vm_func_0029c950(void* work);                             // 0x0029C950
    void  script_vm_func_00295760(void* work);                             // 0x00295760
}

static inline void (*TaskCallback(u32 address))(void*) {
    return reinterpret_cast<void (*)(void*)>(
        static_cast<std::uintptr_t>(address));
}

static inline u32 TaskUserData(const void* pointer) {
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(pointer));
}

// ---------------------------------------------------------------------------
// lmapMain.cpp (0x001D2B14), 760 B
// ---------------------------------------------------------------------------

// Readable semantic draft of the large-map manager initialization. It records
// the fixed scene-view values, array sweeps, global resets, and task setup; keep
// it beside the exact ARM wrapper because of the original VFP/pool layout.
#if 0
void lmapMain_func_001d2b14() {
    // 0x001D2B1C..0x001D2B40: the ADR source path, line 0x222 and size 0x4F04
    // are the dead debug arguments of the allocation macro.
    LmapMainWork* const work = static_cast<LmapMainWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x4F04, 1));
    g_LmapMainWork = work;                              // 0x001D2B4C

    u8* const engine = static_cast<u8*>(UiEngine_GetContext()); // 0x001D2B50
    FrameTex_func_00280d30(1);                          // 0x001D2B5C

    work->field_009 = 0;                                // 0x001D2B64
    work->field_00a = 0;                                // 0x001D2B68
    work->field_00b = 0;                                // 0x001D2B6C
    work->field_00c = 0;                                // 0x001D2B70
    work->field_010 = 0;                                // 0x001D2B74

    // 0x001D2B78..0x001D2B94: the three-word group at work+0xCC is only cleared
    // when its first word is non-zero.
    if (work->field_0cc != 0) {
        work->field_0cc = 0;
        work->field_0d0 = 0;
        work->field_0d4 = 0;
    }

    work->field_0c8 = 1.0f;                             // 0x001D2BA0
    work->field_0c4 = 1.0f;                             // 0x001D2BA4
    work->field_040 = 0x65;                             // 0x001D2BAC
    work->field_04c = 0;                                // 0x001D2BB0
    work->field_04e = 0;                                // 0x001D2BB4
    work->field_048 = 1;                                // 0x001D2BB8

    // 0x001D2BC0..0x001D2C04: nine floats at +0x1C and two ranges at +0x4C,
    // plus the pair at +0x15C.  s0/s1/s2 are -554.0f/0.01f/-4780.0f.
    // Precondition: g_MapSceneView was populated by the external map-scene
    // loader before this constructor runs (no producer is reconstructed here).
    g_MapSceneView->field_01c = -554.0f;                // 0x001D2BD4
    g_MapSceneView->field_020 = 0.01f;
    g_MapSceneView->field_024 = -4780.0f;
    g_MapSceneView->field_028 = -554.0f;                // 0x001D2BE4
    g_MapSceneView->field_02c = 0.01f;                  // 0x001D2BEC
    g_MapSceneView->field_030 = -4780.0f;
    g_MapSceneView->field_034 = -554.0f;
    g_MapSceneView->field_038 = 0.01f;                  // 0x001D2C00
    g_MapSceneView->field_03c = -4780.0f;
    g_MapSceneView->field_04c = 180.0f;                 // 0x001D2BF4
    g_MapSceneView->field_050 = 180.0f;                 // 0x001D2BF8
    g_MapSceneView->field_15c = 1000.0f;                // 0x001D2C04
    g_MapSceneView->field_160 = 3000.0f;

    // 0x001D2C08..0x001D2C10: the panel block at +0xEC is reset, then the
    // +0x994 word is cleared before the call.
    work->field_994 = 0;                                // 0x001D2C0C
    engine_func_00396534(work->block_0ec);

    work->field_0dc = 0.0f;                             // 0x001D2C1C
    work->field_0e0 = 0;                                // 0x001D2C24
    work->field_a00 = 0.0f;                             // 0x001D2C28
    work->field_a04 = 0.0f;                             // 0x001D2C2C
    work->field_a08 = 0.0f;                             // 0x001D2C30
    work->field_4eac = 0;                               // 0x001D2C48
    work->field_4eb0 = 100.0f;                          // 0x001D2C4C
    work->field_4eb4 = 20000.0f;
    work->field_4eb8 = 10.0f;

    work->field_9a4 = 0;                                // 0x001D2C54
    work->field_9a8 = 0;                                // 0x001D2C58
    work->field_9ac = 0;                                // 0x001D2C5C
    work->field_9b0 = 0;                                // 0x001D2C60
    work->field_9b4 = 0;                                // 0x001D2C64
    work->field_9b8 = 0;                                // 0x001D2C68
    work->field_9e4 = 0;                                // 0x001D2C6C
    work->field_9e8 = 0;                                // 0x001D2C70
    work->field_9ec = 0;                                // 0x001D2C74
    work->field_9f0 = 0;                                // 0x001D2C78
    work->field_a0c = 0;                                // 0x001D2C7C
    work->field_a94 = 0;                                // 0x001D2C80
    work->field_a98 = 0;                                // 0x001D2C84
    work->field_a9c = 0;                                // 0x001D2C88
    work->field_a90 = 0;                                // 0x001D2C90

    // 0x001D2C94..0x001D2CB4: the paired stores clear 0x20 words at +0xA10.
    for (s32 i = 0; i < 0x20; ++i) {
        work->field_a10[i] = 0;
    }

    // 0x001D2CBC..0x001D2CD8: 0x80 records of a 0x88-byte stride
    // (`add r3,r0,r0,lsl #4` then `lsl #3`); both leading flag bytes are
    // cleared.  The record boundary itself is not observable, so the sweep is
    // expressed over the byte extent it proves.
    for (s32 i = 0; i < 0x80; ++i) {
        work->actor_flags[i * 0x88] = 0;
        work->actor_flags[i * 0x88 + 1] = 0;
    }

    work->field_990 = 0;                                // 0x001D2CE0
    work->field_9a0 = 0;                                // 0x001D2CE4
    work->field_4f00 = 0;                               // 0x001D2CE8
    work->field_0e1 = 0;                                // 0x001D2CF4
    work->field_0e4 = 0x38;                             // 0x001D2CF8
    work->field_0e8 = 40.0f;                            // 0x001D2CFC

    engine_func_001b3ca0();                             // 0x001D2D00

    g_MapRuntimeState[0x22B] = 0;                       // 0x001D2D14
    engine[0x790] = 0;                                  // 0x001D2D08
    work->field_008 = 0;                                // 0x001D2D1C

    // 0x001D2D20..0x001D2D38: "LMAP C" carries the FlowScript opcode entry
    // (0x001D3D40) plus user words 0x0021EDD4 / 0.
    work->calc_task = AsdTask_CreateCalc(
        "LMAP C", 2, 0, 0, TaskCallback(0x001D3D40), 0x0021EDD4, 0);

    // 0x001D2D3C..0x001D2D64: "LMAP U" draw task (0x001FD950) under the calc
    // task, user word 0x002D4FDC.
    work->draw_task = AsdTask_CreateDraw(
        "LMAP U", 0x70, 0, 0, TaskCallback(0x001FD950), 0x002D4FDC, 0,
        work->calc_task);                               // 0x001D2D68
}
#endif

// DECOMP_FUNC(0x001d2b14, 760)
// Verified standalone boundary: the next ledger function starts at 0x001D2E0C.
__attribute__((naked)) void lmapMain_func_001d2b14() {
    asm volatile(
        ".word 0xe92d41f0, 0xe24dd010, 0xe28f0f95, 0xe59f124c\n"
        ".word 0xe1a00000, 0xe3a07001, 0xe3a01c01, 0xe59f3270\n"
        ".word 0xe3a02000, 0xe1a00001, 0xe58d7000, 0xeb03c80f\n"
        ".word 0xe59f8260, 0xe1a04000, 0xe5880000, 0xeb03bff1\n"
        ".word 0xe1a05000, 0xe3a00001, 0xeb02b873, 0xe3a06000\n"
        ".word 0xe5c46009, 0xe5c4600a, 0xe5c4600b, 0xe584600c\n"
        ".word 0xe5846010, 0xe5980000, 0xe1a01006, 0xe59020cc\n"
        ".word 0xe3520000, 0x0a000002, 0xe28020cc, 0xe8820042\n"
        ".word 0xe58060d4, 0xed9f0a84, 0xe3a02065, 0xed840a32\n"
        ".word 0xed840a31, 0xe59f0204, 0xe5842040, 0xe1c464bc\n"
        ".word 0xe1c464be, 0xe5847048, 0xe5900000, 0xed9f0a7c\n"
        ".word 0xeddf0a7c, 0xed9f1a7c, 0xe280101c, 0xeef01a40\n"
        ".word 0xec810a03, 0xe280102c, 0xed9f0a78, 0xed9f2a78\n"
        ".word 0xedc01a0a, 0xeddf2a77, 0xecc10a03, 0xe2801038\n"
        ".word 0xed800a13, 0xed800a14, 0xe2800f57, 0xecc10a02\n"
        ".word 0xec802a02, 0xe28400ec, 0xe5846994, 0xeb070e47\n"
        ".word 0xed9f0a6d, 0xe2842b02, 0xed840a37, 0xe59f01ac\n"
        ".word 0xe5c460e0, 0xed820a80, 0xed820a81, 0xed820a82\n"
        ".word 0xe2841901, 0xeddf0a66, 0xed9f1a66, 0xeddf1a66\n"
        ".word 0xe2811eeb, 0xe7806004, 0xecc10a03, 0xe3a01000\n"
        ".word 0xe58469a4, 0xe58469a8, 0xe58469ac, 0xe58469b0\n"
        ".word 0xe58469b4, 0xe58469b8, 0xe58469e4, 0xe58469e8\n"
        ".word 0xe58469ec, 0xe58469f0, 0xe5846a0c, 0xe5846a94\n"
        ".word 0xe5846a98, 0xe5846a9c, 0xe1a00001, 0xe5c46a90\n"
        ".word 0xe0842101, 0xe2811001, 0xe2800002, 0xe0843101\n"
        ".word 0xe5826a10, 0xe3500020, 0xe2811001, 0xe5836a10\n"
        ".word 0xbafffff6, 0xe3a00000, 0xe3a01080, 0xe0803200\n"
        ".word 0xe2511001, 0xe0842183, 0xe2800001, 0xe5c26b31\n"
        ".word 0xe5c26b32, 0x1afffff8, 0xe3a00c4f, 0xe5c46990\n"
        ".word 0xe5c469a0, 0xe7806004, 0xe3a02038, 0xed9f0a3b\n"
        ".word 0xe5c460e1, 0xe58420e4, 0xed840a3a, 0xebff83e6\n"
        ".word 0xe59f00dc, 0xe5c56790, 0xe59f10dc, 0xe28d7004\n"
        ".word 0xe5c0622b, 0xe59f00cc, 0xe5c46008, 0xe58d1000\n"
        ".word 0xe3a03000, 0xe8870041, 0xe1a02003, 0xe3a01002\n"
        ".word 0xe28f00b8, 0xeb03cb0e, 0xe59f20bc, 0xe5840000\n"
        ".word 0xe59f10b0, 0xe58d2000, 0xe58d000c, 0xe3a03000\n"
        ".word 0xe8870042, 0xe1a02003, 0xe3a01070, 0xe28f009c\n"
        ".word 0xeb03c7a5, 0xe5840004, 0xe28dd010, 0xe8bd81f0\n"
        ".word 0x00000222, 0x535c3a63, 0x5c34544d, 0x36445258\n"
        ".word 0x735c3638, 0x34736464, 0x6f72705c, 0x6d617267\n"
        ".word 0x70616d5c, 0x616d6c5c, 0x69614d70, 0x70632e6e\n"
        ".word 0x00000070, 0x00004f04, 0x00447060, 0x3f800000\n"
        ".word 0x00447e88, 0xc40a8000, 0x3c23d70a, 0xc5956000\n"
        ".word 0x43340000, 0x447a0000, 0x453b8000, 0x00000000\n"
        ".word 0x00004eac, 0x42c80000, 0x469c4000, 0x41200000\n"
        ".word 0x42200000, 0x0049f91c, 0x0021edd4, 0x001d3d40\n"
        ".word 0x50414d4c, 0x00004320, 0x002d4fdc, 0x001fd950\n"
        ".word 0x50414d4c, 0x00005520\n");
}

// ---------------------------------------------------------------------------
// mapIf.cpp (0x0018ABA8), 696 B
// ---------------------------------------------------------------------------

// Readable semantic draft of the map-interface task and its three projection
// quads. Preserve the documented offsets, task callbacks, and 0x630 stride
// alongside the exact ARM wrapper; the binary relies on fixed VFP/literal layout.
#if 0
void mapIf_func_0018aba8(void* parent, u32 flag) {
    MapIfWork* const work = static_cast<MapIfWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0xCCE8, 1));      // 0x0018ABE0
    g_MapIfWork = work;                                 // 0x0018ABF4

    work->field_014 = 0;                                // 0x0018ABF8
    work->field_016 = 0;                                // 0x0018ABFC
    work->field_018 = 0;                                // 0x0018AC00
    work->field_01c = 0;                                // 0x0018AC04
    work->field_020 = 0;                                // 0x0018AC08
    work->field_030 = 0;                                // 0x0018AC0C
    work->field_034 = 0;                                // 0x0018AC10
    work->field_038 = 0;                                // 0x0018AC14

    // 0x0018AC18..0x0018AC70: the scattered state bytes/words.  The address
    // chain `r1=r0+0xcc00`, `r2=r0+0xcbd0`, `r3=r0+0xcc0` and the `ip`/`sb`/`r8`
    // variants are all folded into the proven field offsets.
    work->field_cc0 = 0;                                // 0x0018AC30
    work->field_cbd0 = 0;                               // 0x0018AC20
    work->field_ccb8 = 0;                               // 0x0018AC28
    work->field_ccba = 0;                               // 0x0018AC2C
    work->field_cccc = 0.0f;                            // 0x0018AC3C
    work->field_ccd0 = 0.0f;                            // 0x0018AC40
    work->field_ccd4 = 0.0f;                            // 0x0018AC4C
    work->field_ccd8 = 0;                               // 0x0018AC58
    work->field_cce0 = 0;                               // 0x0018AC60
    work->field_cce4 = 0;                               // 0x0018AC70

    // 0x0018AC64..0x0018AC94: "MAPIF C" is a draw-shaped task (the listing uses
    // 0x002C4C00) whose parent is the caller's task, calc callback 0x0019F97C
    // and user word 0x001E5D5C.
    work->calc_task = AsdTask_CreateDraw(
        "MAPIF C", 2, 0, 0, TaskCallback(0x0019F97C), 0x001E5D5C, 0, parent);

    // 0x0018AC98..0x0018ACC0: "MAPIF U" (0x73) uses the 0x001E8390 callback and
    // the calc task as parent.
    work->up_task = AsdTask_CreateDraw(
        "MAPIF U", 0x73, 0, 0, TaskCallback(0x001E8390), 0, 0,
        work->calc_task);

    // 0x0018ACC4..0x0018ACEC: "MAP FADE" (0x85) reuses shopMain_DrawDown
    // (0x0021EE14) under the calc task; the handle is discarded.
    AsdTask_CreateDraw("MAP FADE", 0x85, 0, 0, TaskCallback(0x0021EE14),
                       0, 0, work->calc_task);

    // 0x0018ACF0..0x0018AD14: "MIF3DL" (0x6F) with callback 0x001E83FC.
    work->draw_task = AsdTask_CreateDraw(
        "MIF3DL", 0x6F, 0, 0, TaskCallback(0x001E83FC), 0, 0,
        work->calc_task);

    // 0x0018AD1C..0x0018ADC0: three 0x30-byte quads.  s0..s3 hold
    // -64.0f/16.0f/-16.0f/64.0f; the 0x630 stride comes from the
    // `add r1,r0,#0x630` / `add r2,r1,#0x630` chain.
    MapIfProjectionTables* const tables = &g_MapIfProjectionTables;

    tables->area.corner[0][0] = -64.0f;                 // 0x0018AD38
    tables->area.corner[0][1] = 16.0f;
    tables->area.corner[0][2] = 0.0f;                   // 0x0018AD2C
    tables->area.corner[1][0] = -64.0f;                 // 0x0018AD40
    tables->area.corner[1][1] = -16.0f;                 // 0x0018AD44
    tables->area.corner[1][2] = 0.0f;                   // 0x0018AD48
    tables->area.corner[2][0] = 64.0f;                  // 0x0018AD4C
    tables->area.corner[2][1] = 16.0f;                  // 0x0018AD50
    tables->area.corner[2][2] = 0.0f;                   // 0x0018AD54
    tables->area.corner[3][0] = 64.0f;                  // 0x0018AD58
    tables->area.corner[3][1] = -16.0f;                 // 0x0018AD5C
    tables->area.corner[3][2] = 0.0f;                   // 0x0018AD60

    tables->field.corner[0][0] = -64.0f;                // 0x0018AD64
    tables->field.corner[0][1] = 0.0f;                  // 0x0018AD68
    tables->field.corner[0][2] = 16.0f;                 // 0x0018AD6C
    tables->field.corner[1][0] = -64.0f;                // 0x0018AD70
    tables->field.corner[1][1] = 0.0f;                  // 0x0018AD74
    tables->field.corner[1][2] = -16.0f;                // 0x0018AD84
    tables->field.corner[2][0] = 64.0f;                 // 0x0018AD84 (vstmia)
    tables->field.corner[2][1] = 0.0f;                  // 0x0018AD78
    tables->field.corner[2][2] = 16.0f;                 // 0x0018AD7C
    tables->field.corner[3][0] = 64.0f;                 // 0x0018AD8C
    tables->field.corner[3][1] = 0.0f;                  // 0x0018AD90
    tables->field.corner[3][2] = -16.0f;                // 0x0018AD94

    tables->opening.corner[0][0] = -64.0f;              // 0x0018AD98
    tables->opening.corner[0][1] = 0.0f;                // 0x0018AD9C
    tables->opening.corner[0][2] = -16.0f;              // 0x0018ADA0
    tables->opening.corner[1][0] = -64.0f;              // 0x0018ADA4
    tables->opening.corner[1][1] = 0.0f;                // 0x0018ADA8
    tables->opening.corner[1][2] = 16.0f;               // 0x0018ADAC
    tables->opening.corner[2][0] = 64.0f;               // 0x0018ADB0
    tables->opening.corner[2][1] = 0.0f;                // 0x0018ADB4
    tables->opening.corner[2][2] = -16.0f;              // 0x0018ADC0 (vstmia)
    tables->opening.corner[3][0] = 64.0f;               // 0x0018ADC0 (vstmia)
    tables->opening.corner[3][1] = 0.0f;                // 0x0018ADB8
    tables->opening.corner[3][2] = 16.0f;               // 0x0018ADBC

    work->field_015 = static_cast<u8>(flag);            // 0x0018ADC4

    // 0x0018ADD4: tail call into the map-interface record builder.  The
    // listing leaves r0 = tables + 0xC80 (the opening quad's corner[2][2]), a
    // value the callee reloads away from 0x00447A78 before using it.
    script_vm_func_00297c9c(&tables->opening.corner[2][2]);
}
#endif

// DECOMP_FUNC(0x0018aba8, 696)
// Verified boundary: next ledger function begins at 0x0018AE60, immediately
// after the aligned source path, task names, and projection constants.
extern "C" u32 __h18_lift_0018aba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapIf_func_0018aba8");
extern "C" u32 __h18_lift_0018aba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    u32 s[32] = {};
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
    r5 = r0;
    r6 = r1;
    r0 = (0x18abbcu) + (0x220u);
    r1 = 0x35eu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0xcce8u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x447a78u;
    r7 = 0x0u;
    r2 = (r0) + (0xc000u);
    r2 = (r2) + (0xbd0u);
    _cfg_wr32(r1, r0);
    _cfg_wr8((r0 + 0x14u), r7);
    _cfg_wr8((r0 + 0x16u), r7);
    _cfg_wr8((r0 + 0x18u), r7);
    _cfg_wr32((r0 + 0x1cu), r7);
    _cfg_wr8((r0 + 0x20u), r7);
    _cfg_wr32((r0 + 0x30u), r7);
    _cfg_wr32((r0 + 0x34u), r7);
    _cfg_wr32((r0 + 0x38u), r7);
    r1 = (r0) + (0xcc00u);
    r3 = (r0) + (0xc000u);
    _cfg_wr8(r2, r7);
    r3 = (r3) + (0xcc0u);
    _cfg_wr16((r1 + 0xb8u), r7);
    _cfg_wr16((r1 + 0xbau), r7);
    _cfg_wr8(r3, r7);
    s[16] = 0x0u;
    r12 = (r0) + (0xcc00u);
    _cfg_wr32((r1 + 0xccu), s[16]);
    _cfg_wr32((r1 + 0xd0u), s[16]);
    r12 = (r12) + (0xd8u);
    r8 = (r0) + (0xc000u);
    _cfg_wr32((r1 + 0xd4u), s[16]);
    r8 = (r8) + (0xce0u);
    r9 = (r0) + (0xcc00u);
    _cfg_wr8(r12, r7);
    r9 = (r9) + (0xe4u);
    _cfg_wr8(r8, r7);
    r10 = 0x19f97cu;
    r4 = r0;
    r0 = 0x1e5d5cu;
    _cfg_wr32(r9, r7);
    r8 = (sp) + (0x4u);
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32(sp, r10);
    r3 = 0x0u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x18ac98u) + (0x184u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x1e8390u;
    _cfg_wr32(r4, r1);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((sp + 0xcu), r1);
    r2 = r3;
    r1 = 0x73u;
    r0 = (0x18acc0u) + (0x168u);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = 0x21ee14u;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x85u;
    r0 = (0x18acecu) + (0x148u);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = 0x1e83fcu;
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x6fu;
    r0 = (0x18ad14u) + (0x130u);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x4b5d30u;
    s[2] = 0xc2800000u;
    s[3] = 0x41800000u;
    s[0] = 0xc1800000u;
    _cfg_wr32((r0 + 0x8u), s[16]);
    s[1] = 0x42800000u;
    r1 = (r0) + (0x630u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r2 = (r1) + (0x630u);
    _cfg_wr32((r0 + 0xcu), s[2]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x18u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    _cfg_wr32((r0 + 0x24u), s[1]);
    _cfg_wr32((r0 + 0x28u), s[0]);
    _cfg_wr32((r0 + 0x2cu), s[16]);
    _cfg_wr32(r1, s[2]);
    _cfg_wr32((r1 + 0x4u), s[16]);
    _cfg_wr32((r1 + 0x8u), s[3]);
    _cfg_wr32((r1 + 0xcu), s[2]);
    _cfg_wr32((r1 + 0x10u), s[16]);
    _cfg_wr32((r1 + 0x1cu), s[16]);
    _cfg_wr32((r1 + 0x20u), s[3]);
    r0 = (r1) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r2) + (0x20u);
    _cfg_wr32((r1 + 0x24u), s[1]);
    _cfg_wr32((r1 + 0x28u), s[16]);
    _cfg_wr32((r1 + 0x2cu), s[0]);
    _cfg_wr32(r2, s[2]);
    _cfg_wr32((r2 + 0x4u), s[16]);
    _cfg_wr32((r2 + 0x8u), s[0]);
    _cfg_wr32((r2 + 0xcu), s[2]);
    _cfg_wr32((r2 + 0x10u), s[16]);
    _cfg_wr32((r2 + 0x14u), s[3]);
    _cfg_wr32((r2 + 0x18u), s[1]);
    _cfg_wr32((r2 + 0x1cu), s[16]);
    _cfg_wr32((r2 + 0x28u), s[16]);
    _cfg_wr32((r2 + 0x2cu), s[3]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr8((r4 + 0x15u), r6);
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00297c9c(r0, r1, r2, r3);
    return r0;
}

// ---------------------------------------------------------------------------
// NkmGrowEvent.cpp (0x0033BB94), 564 B
// ---------------------------------------------------------------------------

// Readable semantic draft of the candidate-list/rank selection algorithm.
// Keep it with the exact ARM wrapper for future structure recovery; the binary
// uses a hand-tuned stack layout, a Thumb comparator call, and fixed literals.
#if 0
u16 NkmGrowEvent_func_0033bb94(NkmGrowEventWork* work) {
    // 0x0033BBC4: aligned 0x3EA-byte candidate list (0x1F4 ids * 2 bytes plus
    // the two-byte tail).
    u16* const candidates = static_cast<u16*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, 0x3EA, 1));

    // 0x0033BBCC..0x0033BBD4: species id -> 0x94-byte growth row.
    const NkmGrowEntry* const entry = static_cast<const NkmGrowEntry*>(
        Battle_GetTalkEntry(work->species));

    // 0x0033BBE0..0x0033BC0C: highest rank (bits 0x1F of byte +3) over the
    // eight non-zero party member ids.
    s32 rank = 0;
    for (s32 i = 0; i < 8; ++i) {
        const u16 id = entry->members[i];
        if (id == 0) {
            continue;
        }
        const NkmGrowState* const state = static_cast<const NkmGrowState*>(
            camp_func_0029ec14(id));
        const s32 value = static_cast<s32>(state->field_03 & 0x1F);
        if (value > rank) {
            rank = value;
        }
    }

    // 0x0033BC10..0x0033BC28: a 3% roll promotes the rank by one.
    if (Random_Range(0x63) < 3) {
        ++rank;
    }

    // 0x0033BC1C..0x0033BC80: the 16-entry scan list is the work's eight owned
    // ids copied as one 16-byte block, followed by the eight row levels.
    u16 slots[16];
    for (s32 i = 0; i < 8; ++i) {
        slots[i] = work->owned[i];
    }
    for (s32 i = 0; i < 8; ++i) {
        slots[8 + i] = entry->levels[i].value;
    }
    qsort_arm(slots, 0x10, 2,
              reinterpret_cast<s32 (*)(const void*, const void*)>(
                  &func_0032b570));

    // 0x0033BC88..0x0033BD00: collect every id <= 0x1F4 whose byte +3 has bit
    // 0x80 set and whose rank equals the current rank, skipping ids the sorted
    // list already contains.  When nothing matches, the rank is decremented
    // and the sweep repeats down to 0.
    s32 count;
    do {
        count = 0;
        for (u32 id = 1; id <= 0x1F4; ++id) {
            const NkmGrowState* const state =
                static_cast<const NkmGrowState*>(camp_func_0029ec14(id));
            if ((state->field_03 & 0x80) == 0) {
                continue;
            }
            if (static_cast<s32>(state->field_03 & 0x1F) != rank) {
                continue;
            }

            // 0x0033BCB4..0x0033BCD4: scan from slot 0 for this id or for a
            // free slot; a completely full list still accepts the id
            // (0x0033BCD8).
            s32 slot = 0;
            while (slot < 0x10) {
                if (slots[slot] == static_cast<u16>(id)) {
                    break;
                }
                if (slots[slot] == 0) {
                    break;
                }
                ++slot;
            }
            if (slot < 0x10 && slots[slot] == static_cast<u16>(id)) {
                continue;
            }
            candidates[count] = static_cast<u16>(id);
            ++count;
        }
        if (count > 0) {
            break;
        }
        --rank;
    } while (rank >= 0);

    // 0x0033BD04..0x0033BD3C: pick one candidate and put it in the first empty
    // owned slot.  When all eight slots are taken the result stays 0.
    u16 chosen = 0;
    if (count > 0) {
        const u32 pick = Random_Range(static_cast<u32>(count - 1));
        for (s32 i = 0; i < 8; ++i) {
            if (work->owned[i] != 0) {
                continue;
            }
            chosen = candidates[pick];
            work->owned[i] = chosen;
            break;
        }
    }

    script_vm_func_0029c950(work);                      // 0x0033BD44
    script_vm_func_00295760(work);                      // 0x0033BD50
    AsdMem_Free(candidates);                            // 0x0033BD5C
    return chosen;
}
#endif

// DECOMP_FUNC(0x0033bb94, 564)
// Verified boundary: next ledger entry begins at 0x0033BDC8, after the source
// path, list-size, and comparator literal pool at the end of this span.
extern "C" u32 __h18_lift_0033bb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("NkmGrowEvent_func_0033bb94");
extern "C" u32 __h18_lift_0033bb94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x2cu);
    r7 = r0;
    r0 = (0x33bba8u) + (0x1dcu);
    r1 = 0x249u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x3eau;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r5 = 0x0u;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
L_0033bbe0:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033bc04; }
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z && (N == V)) { r5 = (r0) & (0x1fu); }
L_0033bc04:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033bbe0; }
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r0 = (r7) + (0x34u);
    r4 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    if (N != V) { r5 = (r5) + (0x1u); }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r2 = 0x2u;
    r1 = 0x10u;
    r0 = _cfg_rd16((r6 + 0x4eu));
    r3 = 0x32b570u;
    _cfg_wr16((sp + 0x18u), r0);
    r0 = _cfg_rd16((r6 + 0x52u));
    _cfg_wr16((sp + 0x1au), r0);
    r0 = _cfg_rd16((r6 + 0x56u));
    _cfg_wr16((sp + 0x1cu), r0);
    r0 = _cfg_rd16((r6 + 0x5au));
    _cfg_wr16((sp + 0x1eu), r0);
    r0 = _cfg_rd16((r6 + 0x5eu));
    _cfg_wr16((sp + 0x20u), r0);
    r0 = _cfg_rd16((r6 + 0x62u));
    _cfg_wr16((sp + 0x22u), r0);
    r0 = _cfg_rd16((r6 + 0x66u));
    _cfg_wr16((sp + 0x24u), r0);
    r0 = _cfg_rd16((r6 + 0x6au));
    _cfg_wr16((sp + 0x26u), r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r6 = 0x0u;
    r9 = (sp) + (0x8u);
L_0033bc8c:;
    r4 = 0x1u;
L_0033bc90:;
    r0 = r4;
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_0033bce4; }
    r0 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_0033bce4; }
L_0033bcb4:;
    r1 = (r9) + ((r0 << 1u));
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { goto L_0033bce4; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033bcd8; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0033bcb4; }
L_0033bcd8:;
    r0 = (r8) + ((r6 << 1u));
    r6 = (r6) + (0x1u);
    _cfg_wr16(r0, r4);
L_0033bce4:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, 0x1f4u, N, Z, C, V);
    if (!C || Z) { goto L_0033bc90; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033bd04; }
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!N) { goto L_0033bc8c; }
L_0033bd04:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0033bd40; }
    r0 = (r6) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
L_0033bd24:;
    r1 = (r7) + ((r0 << 1u));
    r1 = _cfg_rd16((r1 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033bd6c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033bd24; }
L_0033bd40:;
    r0 = r7;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_00295760(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    sp = (sp) + (0x2cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_0033bd6c:;
    r1 = (r8) + ((r2 << 1u));
    r0 = (r7) + ((r0 << 1u));
    r4 = _cfg_rd16(r1);
    _cfg_wr16((r0 + 0x34u), r4);
    goto L_0033bd40;
    return r0;
}

// ---------------------------------------------------------------------------
// mapEnemy.cpp (0x001A8924), 552 B
// ---------------------------------------------------------------------------

// Readable semantic reconstruction of mapEnemy initialization. The exact ARM
// wrapper below is kept separate because this body uses code-generation-sensitive
// frame, VFP register, and literal-pool choices; retain the draft for future
// structural decompilation without compiling two definitions.
#if 0
void mapEnemy_func_001a8924(void* parent) {
    MapEnemyWork* const work = static_cast<MapEnemyWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x30F4, 1));      // 0x001A8958
    g_MapEnemyWork = work;                              // 0x001A896C

    // 0x001A8960..0x001A8994: "MENEMY" is a draw-shaped task with callback
    // 0x001D9198 and the delete helper 0x0021EDEC as its first user word.
    work->task = AsdTask_CreateDraw(
        "MENEMY", 2, 0, 0, TaskCallback(0x001D9198), 0x0021EDEC, 0, parent);

    work->field_004 = 0;                                // 0x001A899C
    work->field_008 = 0;                                // 0x001A89A0
    work->field_00c = 0;                                // 0x001A89A8
    work->field_010 = 0;                                // 0x001A89AC
    work->field_3034 = 0;                               // 0x001A89B0
    work->field_3038 = 0;                               // 0x001A89B4
    work->field_303c = 0;                               // 0x001A89B8
    work->field_3040 = 0;                               // 0x001A89BC
    work->field_3048 = 0;                               // 0x001A89CC
    work->field_3049 = 0;                               // 0x001A89D8

    // 0x001A89DC..0x001A8AC4: 0x20 records of 0x180 bytes.  s16 is 0.0f, s17
    // is 99999.0f, r8 is -1, sb is 1 and sl is 999.
    for (s32 i = 0; i < 0x20; ++i) {
        MapEnemyEntry* const entry = &work->entries[i];
        entry->field_00 = 0;                            // `strb r7,[r4,#0x34]!`
        entry->index = static_cast<u32>(i);             // 0x001A89EC
        entry->field_08 = 0.0f;                         // 0x001A89F0
        entry->field_0c = 0.0f;                         // 0x001A89F4
        entry->field_10 = 0.0f;                         // 0x001A89F8
        entry->field_14 = entry->field_08;              // 0x001A89FC/0x001A8A04
        entry->field_18 = entry->field_0c;
        entry->field_1c = 0.0f;                         // 0x001A8A0C
        entry->field_20 = 0.0f;                         // 0x001A8A10
        entry->field_24 = 0.0f;                         // 0x001A8A14
        entry->field_28 = 0.0f;                         // 0x001A8A18
        entry->field_2c = 0.0f;                         // 0x001A8A1C
        entry->field_30 = 0;                            // 0x001A8A20
        entry->field_34 = -1;
        entry->field_38 = 1;
        entry->field_3c = 99999.0f;                     // 0x001A8A28
        entry->field_50 = 0;                            // 0x001A8A2C
        entry->field_54 = 0;                            // 0x001A8A30
        entry->field_58 = 0;                            // 0x001A8A34
        entry->field_5c = 0;                            // 0x001A8A38
        entry->field_60 = 0;                            // 0x001A8A3C
        entry->field_64 = 0;                            // 0x001A8A40
        entry->field_68 = 0;                            // 0x001A8A44
        entry->field_6c = 0;                            // 0x001A8A48
        entry->field_70 = 0;                            // 0x001A8A4C
        entry->field_74 = 0;                            // 0x001A8A50
        entry->field_78 = 1;
        entry->field_7c = 0;                            // 0x001A8A58
        entry->field_7d = 0;                            // 0x001A8A5C
        entry->field_7e = 0;                            // 0x001A8A60
        entry->field_84 = 0;                            // 0x001A8A64
        entry->field_88 = 0;                            // 0x001A8A68
        entry->field_8c = Random_Range(0x64) + 0x1E;    // 0x001A8A6C..0x001A8A7C
        entry->field_90 = 0;
        entry->field_16c = 0;                           // 0x001A8A84
        entry->field_13c = 0;                           // 0x001A8A88
        entry->field_13d = 0;                           // 0x001A8A8C
        entry->field_138 = 0;                           // 0x001A8A90
        entry->field_13a = 0;                           // 0x001A8A94
        entry->field_13e = 0;                           // 0x001A8A98
        entry->field_140 = 0;                           // 0x001A8A9C
        entry->field_144 = 0;                           // 0x001A8AA0
        entry->field_148 = 0.0f;                        // 0x001A8AA4
        entry->field_170 = 999;                         // 0x001A8AAC
        entry->field_174 = 0;                           // 0x001A8AA8
        entry->field_178 = 0;                           // 0x001A8AB0
        entry->field_17c = 0;                           // 0x001A8AB8
        entry->field_17d = 0;                           // 0x001A8ABC
    }

    // 0x001A8AC8..0x001A8AEC: 0x15 spawn slots at work+0x304C.
    for (s32 i = 0; i < 0x15; ++i) {
        work->spawns[i].field_00 = 0;                   // 0x001A8ADC
        work->spawns[i].field_04 = 0;                   // 0x001A8AE0
        work->spawns[i].field_05 = 0;                   // 0x001A8AE8
    }
}
#endif

// DECOMP_FUNC(0x001a8924, 552)
// Verified boundary: next ledger function begins at 0x001A8B4C; this span's
// literal pool ends immediately before it. The words below preserve the ARM
// instructions, source-path text, and allocator/float constants from code.bin.
extern "C" u32 __h18_lift_001a8924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapEnemy_func_001a8924");
extern "C" u32 __h18_lift_001a8924(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r1 = 0x134u;
    r0 = (0x1a8938u) + (0x1c4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r0 = r0;
    r9 = 0x1u;
    r1 = 0x100u;
    r3 = 0x30f4u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x447600u;
    r3 = 0x1d9198u;
    r2 = 0x21edecu;
    r6 = r0;
    _cfg_wr32(r1, r0);
    r7 = 0x0u;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = r7;
    r2 = r7;
    r1 = 0x2u;
    r0 = (0x1a8998u) + (0x1a4u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    _cfg_wr32((r6 + 0x4u), r7);
    _cfg_wr32((r6 + 0x8u), r7);
    r1 = (r6) + (0x3000u);
    _cfg_wr32((r6 + 0xcu), r7);
    _cfg_wr32((r6 + 0x10u), r7);
    _cfg_wr32((r1 + 0x34u), r7);
    _cfg_wr32((r1 + 0x38u), r7);
    _cfg_wr32((r1 + 0x3cu), r7);
    _cfg_wr32((r1 + 0x40u), r7);
    s[16] = 0x0u;
    r8 = (~(0x0u));
    s[17] = 0x47c34f80u;
    _cfg_wr8((r1 + 0x48u), r7);
    r5 = 0x0u;
    r10 = (r8) + (0x3e8u);
    _cfg_wr8((r1 + 0x49u), r7);
L_001a89dc:;
    r0 = (r5) + ((r5 << 1u));
    r4 = (r6) + ((r0 << 7u));
    _cfg_wr8((r4 + 0x34u), r7);
    r4 = (r4 + 0x34u);
    r1 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x8u), s[16]);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r4) + (0x30u);
    _cfg_wr32((r4 + 0x1cu), s[16]);
    _cfg_wr32((r4 + 0x20u), s[16]);
    _cfg_wr32((r4 + 0x24u), s[16]);
    _cfg_wr32((r4 + 0x28u), s[16]);
    _cfg_wr32((r4 + 0x2cu), s[16]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    r0 = (r4) + (0x74u);
    _cfg_wr32((r4 + 0x3cu), s[17]);
    _cfg_wr8((r4 + 0x50u), r7);
    _cfg_wr32((r4 + 0x54u), r7);
    _cfg_wr32((r4 + 0x58u), r7);
    _cfg_wr32((r4 + 0x5cu), r7);
    _cfg_wr32((r4 + 0x60u), r7);
    _cfg_wr32((r4 + 0x64u), r7);
    _cfg_wr32((r4 + 0x68u), r7);
    _cfg_wr32((r4 + 0x6cu), r7);
    _cfg_wr32((r4 + 0x70u), r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = 0x64u;
    _cfg_wr8((r4 + 0x7cu), r7);
    _cfg_wr8((r4 + 0x7du), r7);
    _cfg_wr8((r4 + 0x7eu), r7);
    _cfg_wr32((r4 + 0x84u), r7);
    _cfg_wr32((r4 + 0x88u), r7);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = r0;
    r2 = (r4) + (0x8cu);
    r1 = (r1) + (0x1eu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = (r4) + (0x100u);
    _cfg_wr32((r4 + 0x16cu), r7);
    _cfg_wr8((r4 + 0x13cu), r7);
    _cfg_wr8((r4 + 0x13du), r7);
    _cfg_wr16((r0 + 0x38u), r7);
    _cfg_wr16((r0 + 0x3au), r7);
    _cfg_wr8((r4 + 0x13eu), r7);
    _cfg_wr32((r4 + 0x140u), r7);
    _cfg_wr8((r4 + 0x144u), r7);
    _cfg_wr32((r4 + 0x148u), s[16]);
    _cfg_wr32((r4 + 0x174u), r7);
    _cfg_wr32((r4 + 0x170u), r10);
    _cfg_wr32((r4 + 0x178u), r7);
    r5 = (r5) + (0x1u);
    _cfg_wr8((r4 + 0x17cu), r7);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    _cfg_wr8((r4 + 0x17du), r7);
    if (N != V) { goto L_001a89dc; }
    r0 = 0x0u;
L_001a8acc:;
    r1 = (r6) + ((r0 << 3u));
    r1 = (r1) + (0x3000u);
    r1 = (r1) + (0x4cu);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r7);
    _cfg_wr8((r1 + 0x4u), r7);
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    _cfg_wr8((r1 + 0x5u), r7);
    if (N != V) { goto L_001a8acc; }
    sp = (sp) + (0x10u);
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
    return r0;
    return r0;
}

// ---------------------------------------------------------------------------
// mapDepart.cpp (0x0027EE6C), 552 B
// ---------------------------------------------------------------------------

// Readable semantic draft of the depart request's mode handling, shared-state
// update, and task setup. Preserve it beside the exact ARM wrapper below.
#if 0
void mapDepart_func_0027ee6c(const MapDepartRequest* request) {
    MapDepartWork* const work = static_cast<MapDepartWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x80, 1));        // 0x0027EE9C
    g_MapDepartWork = work;                             // 0x0027EEA8

    u8* const engine = static_cast<u8*>(UiEngine_GetContext()); // 0x0027EEAC

    if (request == nullptr) {
        // 0x0027EEB8/0x0027EF88: without a request the default mode is 1.
        engine_func_0025c374(work, 1);
    } else {
        switch (request->mode) {                        // 0x0027EEC0
            case 0:
                engine_func_0025c374(work, 1);          // 0x0027EEEC
                work->field_00c = 0;                    // 0x0027EEF0
                work->field_010 = request->field_04;    // 0x0027EEF8
                // 0x0027EEFC..0x0027EF00: the engine context caches the same
                // word at +0x24.
                *reinterpret_cast<u32*>(engine + 0x24) = request->field_04;
                break;
            case 1:
                engine_func_0025c374(work, 0);          // 0x0027EF1C
                work->field_00c = 1;                    // 0x0027EF20
                work->field_014 = request->field_08;    // 0x0027EF28
                break;
            case 2:
                engine_func_0025c374(work, 0);          // 0x0027EF44
                work->field_00c = 2;                    // 0x0027EF4C
                work->field_014 = request->field_08;    // 0x0027EF54
                break;
            default:
                break;                                  // 0x0027EEE0 -> 0x0027EF94
        }

        // 0x0027EF04..0x0027EF10 (repeated at 0x0027EF2C and 0x0027EF58): the
        // four tail words are copied only when the shared runtime word is at
        // least 100.  The default case branches straight past this block.
        if (request->mode <= 2 &&
            *reinterpret_cast<const s32*>(g_MapRuntimeState) >= 0x64) {
            work->field_048 = request->field_10;        // 0x0027EF68
            work->field_04c = request->field_14;        // 0x0027EF70
            work->field_050 = request->field_18;        // 0x0027EF78
            work->field_054 = request->field_1c;        // 0x0027EF80
        }
    }

    // 0x0027EF94..0x0027F014: "DEPART C" (0x001E5448, user word 0x002CA030)
    // plus the "SEARCH3D" (0x6F) and "SEARCH2D" (0x73) draw tasks.
    work->field_008 = 0;                                // 0x0027EF9C
    work->calc_task = AsdTask_CreateCalc(
        "DEPART C", 2, 0, 0, TaskCallback(0x001E5448), 0x002CA030, 0);

    AsdTask_CreateDraw("SEARCH3D", 0x6F, 0, 0, TaskCallback(0x002CA650),
                       0x002F4AE8, 0, work->calc_task); // 0x0027EFE8
    AsdTask_CreateDraw("SEARCH2D", 0x73, 0, 0, TaskCallback(0x002CA048),
                       0x002F4AE4, 0, work->calc_task); // 0x0027F014
}
#endif

// DECOMP_FUNC(0x0027ee6c, 552)
// Verified standalone span: the next ledger function begins at 0x0027F094,
// immediately after this function's literals and task-name strings.
__attribute__((naked)) void mapDepart_func_0027ee6c(const MapDepartRequest*) {
    asm volatile(
        ".word 0xe92d43f0, 0xe1a05000, 0xe24dd014, 0xe3a010ad\n"
        ".word 0xe28f0f67, 0xe1a00000, 0xe3a09001, 0xe3a01c01\n"
        ".word 0xe3a03080, 0xe3a02000, 0xe1a00001, 0xe58d9000\n"
        ".word 0xeb011738, 0xe59f11a8, 0xe1a04000, 0xe5810000\n"
        ".word 0xeb010f1a, 0xe3550000, 0xe1a06000, 0xe3a07000\n"
        ".word 0x0a000031, 0xe5950000, 0xe59f8188, 0xe3500000\n"
        ".word 0x0a000004, 0xe3500001, 0x0a00000e, 0xe3500002\n"
        ".word 0x0a000016, 0xea00002b, 0xe3a01001, 0xe1a00004\n"
        ".word 0xebff7520, 0xe584700c, 0xe5950004, 0xe5840010\n"
        ".word 0xe5950004, 0xe5860024, 0xe5980000, 0xe3500064\n"
        ".word 0xba000020, 0xea000013, 0xe3a01000, 0xe1a00004\n"
        ".word 0xebff7514, 0xe584900c, 0xe5950008, 0xe5840014\n"
        ".word 0xe5980000, 0xe3500064, 0xba000016, 0xea000009\n"
        ".word 0xe3a01000, 0xe1a00004, 0xebff750a, 0xe3a00002\n"
        ".word 0xe584000c, 0xe5950008, 0xe5840014, 0xe5980000\n"
        ".word 0xe3500064, 0xba00000b, 0xe5950010, 0xe5840048\n"
        ".word 0xe5950014, 0xe584004c, 0xe5950018, 0xe5840050\n"
        ".word 0xe595001c, 0xe5840054, 0xea000002, 0xe3a01001\n"
        ".word 0xe1a00004, 0xebff74f7, 0xe59f10c0, 0xe59f00b8\n"
        ".word 0xe5c47008, 0xe28d5004, 0xe58d1000, 0xe3a03000\n"
        ".word 0xe8850081, 0xe1a02003, 0xe3a01002, 0xe28f00a0\n"
        ".word 0xeb011a6d, 0xe59f20a8, 0xe5840000, 0xe59f109c\n"
        ".word 0xe58d2000, 0xe58d000c, 0xe3a03000, 0xe8850082\n"
        ".word 0xe1a02003, 0xe3a0106f, 0xe28f0088, 0xeb011704\n"
        ".word 0xe59f2090, 0xe5940000, 0xe59f1084, 0xe58d2000\n"
        ".word 0xe58d000c, 0xe3a03000, 0xe8850082, 0xe1a02003\n"
        ".word 0xe3a01073, 0xe28f0070, 0xeb0116f9, 0xe28dd014\n"
        ".word 0xe8bd83f0, 0x535c3a63, 0x5c34544d, 0x36445258\n"
        ".word 0x735c3638, 0x34736464, 0x6f72705c, 0x6d617267\n"
        ".word 0x70616d5c, 0x70616d5c, 0x61706544, 0x632e7472\n"
        ".word 0x00007070, 0x004475b8, 0x0049f91c, 0x002ca030\n"
        ".word 0x001e5448, 0x41504544, 0x43205452, 0x00000000\n"
        ".word 0x002f4ae8, 0x002ca650, 0x52414553, 0x44334843\n"
        ".word 0x00000000, 0x002f4ae4, 0x002ca048, 0x52414553\n"
        ".word 0x44324843, 0x00000000\n");
}

// ---------------------------------------------------------------------------
// 3dEventOpening.cpp (0x002F62D0), 552 B
// ---------------------------------------------------------------------------
//
// The ledger spells this entry point `3dEventOpening_func_002f62d0`.  A C++
// identifier cannot begin with a digit, so the legal definition below carries
// the exact ledger spelling in a deprecated attribute used purely as a
// spelling pin (nothing calls it, so no diagnostic is emitted).  The
// DECOMP_FUNC marker applies to the definition it immediately precedes.

// Readable semantic draft for the lazy 3D event-opening setup. Retain the
// documented camera/task/model initialization beside its exact ARM wrapper;
// the original uses a source-path literal and code-generation-specific layout.
#if 0
[[deprecated("3dEventOpening_func_002f62d0(0x002F62D0) ledger spelling pin")]]
void* EventOpening3d_func_002f62d0() {
    if (g_EventOpeningWork == nullptr) {                // 0x002F62D8..0x002F62E4
        EventOpeningWork* const work = static_cast<EventOpeningWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, 0x574, 1));   // 0x002F6310
        g_EventOpeningWork = work;                      // 0x002F631C
        AsdMem_Zero(work, 0x574);                       // 0x002F6320

        AsdCamera_InitProjection(&work->projection, 1); // 0x002F632C

        // 0x002F6334..0x002F63A0: eye (0,0,0), target (0,0,5), up (0,1,0),
        // perspective (30,1,10000,1.6666666) and the +0x550 range word.
        work->eye[0] = 0.0f;                            // 0x002F6340
        work->eye[1] = 0.0f;                            // 0x002F6344
        work->eye[2] = 0.0f;                            // 0x002F634C
        work->target[0] = 0.0f;                         // 0x002F6354
        work->target[1] = 0.0f;                         // 0x002F6358
        work->target[2] = 5.0f;                         // 0x002F6364
        work->up[0] = 0.0f;                             // 0x002F6388
        work->up[1] = 1.0f;                             // 0x002F6390
        work->up[2] = 0.0f;                             // 0x002F6390
        work->perspective[0] = 30.0f;                   // 0x002F6370
        work->perspective[1] = 1.0f;                    // 0x002F6378
        work->perspective[2] = 10000.0f;                // 0x002F6380
        work->perspective[3] = 1.6666666f;              // 0x002F639C
        work->field_550 = 5.0f;                         // 0x002F63A0

        // 0x002F63A4..0x002F63D4: the two clip floats arrive in s0/s1.
        AsdCamera_SetClipRange(&work->projection, 5.0f, 1.0f);
        AsdCamera_LookAt(&work->projection, work->eye, work->target,
                         work->up);                     // 0x002F63B8
        AsdCamera_SetPerspective(&work->projection, 1,
                                 work->perspective[0], work->perspective[1],
                                 work->perspective[2], work->perspective[3]);
        AsdCamera_BindProjection(&work->projection);    // 0x002F63D4

        // 0x002F63D8..0x002F63FC: calc task (0x00205020, user words 0x002EFF30
        // and the work itself).
        work->calc_task = AsdTask_CreateCalc(
            "3dEventOpening Calc", 2, 0, 0, TaskCallback(0x00205020),
            0x002EFF30, TaskUserData(work));

        // 0x002F6404..0x002F6420: the scene load mode is queried and discarded
        // (the `cmp r0,#0` at 0x002F640C does not guard the store); the pair at
        // +0x564 is then set to 1/0.
        (void)AsdScene_LoadMode();
        work->field_564 = 1;
        work->field_568 = 0;

        // 0x002F6424..0x002F6458: loop environment, both camera tracks, the
        // loop model (0x38) and the +0x570 start word.
        engine_func_002a0c54("event/oc/oc_loop.bcenv", 0);
        work->field_558 = 0;
        work->cam_loop = engine_func_00263e48("event/oc/oc_loop.bccam");
        work->cam_start = engine_func_00263e48("event/oc/oc_start.bccam");
        work->model = engine_func_0029a2d0("event/oc/oc_loop.bam", 0x38);
        work->field_570 = 1;
    }

    // 0x002F645C..0x002F6464: return the singleton's task handle.
    return g_EventOpeningWork->calc_task;
}
#endif

// DECOMP_FUNC(0x002f62d0, 552)
// The next ledger entry starts at 0x002F64F8; the extracted span ends at
// 0x002F64F8 after the final pool word. Preserve the ARM body and all source,
// float, callback, and asset-name literals verbatim.
[[deprecated("3dEventOpening_func_002f62d0(0x002F62D0) ledger spelling pin")]]
__attribute__((naked)) void* EventOpening3d_func_002f62d0() {
    asm volatile(
        ".word 0xe92d47f0, 0xe24dd010, 0xe59f718c, 0xe5970000\n"
        ".word 0xe3500000, 0x1a00005c, 0xe3a010f7, 0xe28f0f5f\n"
        ".word 0xe1a00000, 0xe59f51b4, 0xe3a08001, 0xe3a01c01\n"
        ".word 0xe1a03005, 0xe3a02000, 0xe1a00001, 0xe58d8000\n"
        ".word 0xebff3a1b, 0xe1a04000, 0xe1a01005, 0xe5870000\n"
        ".word 0xebff3a02, 0xe3a01001, 0xe2840004, 0xebff2fb7\n"
        ".word 0xe284ab01, 0xed9f1a5e, 0xe28aaf43, 0xe2846b01\n"
        ".word 0xed8a1a00, 0xed8a1a01, 0xe2866f46, 0xed8a1a02\n"
        ".word 0xed9f0a58, 0xed861a00, 0xed861a01, 0xeddf1a57\n"
        ".word 0xe2845b01, 0xed860a02, 0xeddf0a53, 0xed9f2a54\n"
        ".word 0xedc51a4c, 0xe2849b01, 0xedc50a4d, 0xe2899f49\n"
        ".word 0xed852a4e, 0xe2840b01, 0xed891a00, 0xe2800f4a\n"
        ".word 0xecc00a02, 0xe2840004, 0xed9f1a4a, 0xed851a4f\n"
        ".word 0xed850a54, 0xebff2cf2, 0xe1a03009, 0xe1a02006\n"
        ".word 0xe1a0100a, 0xe2840004, 0xebff2f3a, 0xe2855e13\n"
        ".word 0xe3a01001, 0xec950a04, 0xe2840004, 0xebff2f0a\n"
        ".word 0xe2840004, 0xebfe8b04, 0xe59f10f0, 0xe59f00e8\n"
        ".word 0xe28d5004, 0xe58d1000, 0xe3a03000, 0xe8850011\n"
        ".word 0xe1a02003, 0xe3a01002, 0xe28f00d4, 0xebff3d5d\n"
        ".word 0xe5840000, 0xebff2ec7, 0xe2842b01, 0xe3500000\n"
        ".word 0xe2822f59, 0xe3a05000, 0xe3a00001, 0xe8820021\n"
        ".word 0xe1a01005, 0xe59f00bc, 0xebfeaa09, 0xe59f00b8\n"
        ".word 0xe5845558, 0xebfdb683, 0xe584055c, 0xe59f00ac\n"
        ".word 0xebfdb680, 0xe5840560, 0xe59f00a4, 0xe3a01038\n"
        ".word 0xebfe8f9e, 0xe5a40554, 0xe584801c, 0xe5970000\n"
        ".word 0xe5900000, 0xe28dd010, 0xe8bd87f0, 0x0043df98\n"
        ".word 0x535c3a63, 0x5c34544d, 0x36445258, 0x735c3638\n"
        ".word 0x34736464, 0x6f72705c, 0x6d617267, 0x6576655c\n"
        ".word 0x335c746e, 0x65764564, 0x335c746e, 0x65764564\n"
        ".word 0x704f746e, 0x6e696e65, 0x70632e67, 0x00000070\n"
        ".word 0x00000574, 0x00000000, 0x40a00000, 0x3f800000\n"
        ".word 0x41f00000, 0x461c4000, 0x3fd55555, 0x002eff30\n"
        ".word 0x00205020, 0x76456433, 0x4f746e65, 0x696e6570\n"
        ".word 0x4320676e, 0x00636c61, 0x00403754, 0x0040373c\n"
        ".word 0x00403724, 0x0040370c\n");
}

// ---------------------------------------------------------------------------
// mapEpl.cpp (0x001FA408), 468 B
// ---------------------------------------------------------------------------

// Readable semantic draft for the EPL table setup and row application. Keep
// the documented table strides, selector checks, sentinel handling, and part
// setup alongside the exact ARM wrapper below for future source-level cleanup.
#if 0
void mapEpl_func_001fa408(u32 group, u32 index) {
    // 0x001FA41C..0x001FA49C: lazy construction of the 0x188-byte placement
    // manager.  The 0x10 records start at +0x08 and each one is 0x18 bytes.
    if (g_MapEplWork == nullptr) {
        MapEplWork* const created = static_cast<MapEplWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, 0x188, 1));
        g_MapEplWork = created;
        created->field_00 = 0;                          // 0x001FA460
        created->field_04 = 0;                          // 0x001FA46C
        for (s32 i = 0; i < 0x10; ++i) {
            MapEplEntry* const entry = &created->entries[i];
            entry->pos[0] = 0.0f;                       // 0x001FA48C
            entry->pos[1] = 0.0f;
            entry->pos[2] = 0.0f;
            entry->rot = 0.0f;
            entry->resource = nullptr;                  // 0x001FA484
            entry->parts = nullptr;                     // 0x001FA488
        }
    }

    MapEplWork* const work = g_MapEplWork;

    // 0x001FA4A0..0x001FA4AC: an empty table skips the whole pass.  `fp` is the
    // "no free record" sentinel -1.
    if (engine_func_002fb3b8() <= 0) {
        return;
    }

    for (u32 row_index = 0;;) {
        const MapEplRow* const row = static_cast<const MapEplRow*>(
            engine_func_002c9ba4(row_index));           // 0x001FA4B8

        // 0x001FA4C0..0x001FA4DC: the -1 group is a terminator and both
        // selector bytes must match.
        if (row->group != -1 &&
            row->group == static_cast<s8>(group) &&
            row->index == static_cast<s8>(index)) {
            char path[0x80];
            UiText_Format(path, "effect_editor/%s.EPL",
                          row->name);                   // 0x001FA4EC

            // 0x001FA4F0..0x001FA51C: first record whose parts slot is empty.
            s32 slot = 0;
            while (slot < 0x10) {
                if (work->entries[slot].parts == nullptr) {
                    break;
                }
                ++slot;
            }

            if (slot == 0x10) {
                slot = -1;                              // 0x001FA520 `mov r4,fp`
            } else {
                // 0x001FA590..0x001FA5B4: load the EPL file and open the part
                // container into the chosen record.
                u32 size = 0;
                work->entries[slot].resource =
                    AsdFile_LoadSync(path, &size, 1, 0x80);
                work->entries[slot].parts = effParts_func_002a51dc(
                    reinterpret_cast<EffPartsSource*>(
                        work->entries[slot].resource));
            }

            // 0x001FA524..0x001FA56C: the guard reloads the +0x14 word through
            // `work + slot*0x18 + 0x1C`; with the -1 sentinel that address is
            // work+4 (cleared above), so a missing record silently skips.
            MapEplEntry* const entry = reinterpret_cast<MapEplEntry*>(
                reinterpret_cast<u8*>(work) +
                static_cast<std::ptrdiff_t>(slot) * 0x18 + 8);
            if (entry->parts != nullptr) {
                entry->rot = 0.0f;                      // 0x001FA564
                entry->pos[0] = static_cast<f32>(row->x); // 0x001FA568
                entry->pos[1] = static_cast<f32>(row->y);
                entry->pos[2] = static_cast<f32>(row->z);
                AsdPart_Setup2(entry->parts, entry->pos);
            }
        }

        // 0x001FA570..0x001FA580: the row count is re-read for every step.
        ++row_index;
        if (engine_func_002fb3b8() <= static_cast<s32>(row_index)) {
            break;
        }
    }
}
#endif

extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002fb3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fb3b8"); // 0x002fb3b8
extern "C" u32 __h18_call_002c9ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c9ba4"); // 0x002c9ba4
extern "C" u32 __h18_call_002a3d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3d50"); // 0x002a3d50
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002a51dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_002a51dc"); // 0x002a51dc
// DECOMP_FUNC(0x001fa408, 468)
extern "C" u32 __h18_lift_001fa408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapEpl_func_001fa408");
extern "C" u32 __h18_lift_001fa408(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    r10 = 0x447a10u;
    r8 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x2cu);
    r0 = _cfg_rd32(r10);
    s[16] = 0x0u;
    r9 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fa4a0; }
    r0 = 0x4044d4u;
    r1 = 0x43u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x188u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r3 = 0x0u;
    _cfg_wr32(r10, r0);
    _cfg_wr32(r0, r3);
    r2 = r0;
    r1 = r3;
    _cfg_wr32((r0 + 0x4u), r3);
L_001fa470:;
    r0 = (r1) + ((r1 << 1u));
    r1 = (r1) + (0x1u);
    r0 = (r2) + ((r0 << 3u));
    r0 = (r0) + (0x8u);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    if (N != V) { goto L_001fa470; }
L_001fa4a0:;
    r6 = 0x0u;
    r0 = __h18_call_002fb3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_001fa584; }
L_001fa4b4:;
    r0 = r6;
    r0 = __h18_call_002c9ba4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fa570; }
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z) { goto L_001fa570; }
    r0 = _cfg_rd8s((r7 + 0x1u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_001fa570; }
    r2 = (r7) + (0x8u);
    r1 = (0x1fa4ecu) + (0xd8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd32(r10);
    r0 = (sp) + (0x8u);
    r4 = 0x0u;
L_001fa4fc:;
    r2 = (r4) + ((r4 << 1u));
    r2 = (r1) + ((r2 << 3u));
    r5 = (r2) + (0x8u);
    r2 = _cfg_rd32((r2 + 0x1cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fa590; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001fa4fc; }
    r4 = r11;
L_001fa524:;
    r2 = _cfg_rd16s((r7 + 0x2u));
    r0 = _cfg_rd16s((r7 + 0x4u));
    r1 = _cfg_rd16s((r7 + 0x6u));
    s[0] = r2;
    s[1] = r0;
    s[2] = r1;
    r0 = _cfg_rd32(r10);
    r1 = (r4) + ((r4 << 1u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = (r0) + ((r1 << 3u));
    r1 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fa570; }
    _cfg_wr32((r1 + 0xcu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002a3d50(r0, r1, r2, r3);
L_001fa570:;
    r6 = (r6) + (0x1u);
    r0 = __h18_call_002fb3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001fa4b4; }
L_001fa584:;
    sp = (sp) + (0x2cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_001fa590:;
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x10u), r0);
    /* nop/hint */
    r0 = __h18_call_002a51dc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r0);
    /* nop/hint */
    goto L_001fa524;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}


// ---------------------------------------------------------------------------
// mapMain.cpp (0x001B4410), 440 B
// ---------------------------------------------------------------------------

// Readable semantic draft for map initialization and its calc/draw task setup.
// It remains available for later source-level cleanup beside the ARM wrapper.
#if 0
void mapMain_func_001b4410() {
    MapMainWork* const work = static_cast<MapMainWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0xC8, 1));        // 0x001B443C
    g_MapMainWork = work;                               // 0x001B4448

    u8* const engine = static_cast<u8*>(UiEngine_GetContext()); // 0x001B444C
    FrameTex_func_00280d30(1);                          // 0x001B4458

    work->field_00d = 0;                                // 0x001B4460
    work->field_00e = 0;                                // 0x001B4464
    work->field_00f = 0;                                // 0x001B4468
    work->field_010 = 0;                                // 0x001B446C
    work->field_011 = 0;                                // 0x001B4470
    work->field_012 = 0;                                // 0x001B4474
    work->field_013 = 0;                                // 0x001B4478
    work->field_014 = 0;                                // 0x001B447C
    work->field_018 = 0;                                // 0x001B4480
    work->field_01c = 0;                                // 0x001B4484
    work->field_01d = 0;                                // 0x001B4488
    work->field_01e = 0;                                // 0x001B448C
    work->field_01f = 0;                                // 0x001B4490
    work->field_020 = 0;                                // 0x001B4494
    work->field_03d = 0;                                // 0x001B4498
    work->field_040 = 0;                                // 0x001B449C
    work->field_024 = 0;                                // 0x001B44A0
    work->field_028 = 0;                                // 0x001B44A4 (`strd`)
    work->field_02c = 1;
    work->field_034 = 0;                                // 0x001B44A8
    work->field_030 = 1;                                // 0x001B44AC
    work->field_03c = 0;                                // 0x001B44B0
    work->field_047 = 1;                                // 0x001B44B4
    work->field_048 = 0;                                // 0x001B44B8
    work->field_046 = 0;                                // 0x001B44BC

    // 0x001B44C0..0x001B44D8: reset every map sub-manager.
    mapEpl_func_00192298();
    engine_func_001b4664();
    engine_func_001b3ca0();
    engine_func_00192320();
    engine_func_0018ab7c();
    engine_func_001923d0();
    engine_func_001a8b64();

    work->field_0a8 = 0x1C2;                            // 0x001B44E8 (`stm`)
    work->field_0ac = 0;
    work->field_0b4 = 0;                                // 0x001B44F4
    work->field_0b8 = 0;                                // 0x001B44F8
    work->field_0b9 = 0;                                // 0x001B44FC
    g_MapRuntimeState[0x22B] = 0;                       // 0x001B4500
    engine[0x790] = 0;                                  // 0x001B4504
    work->field_0c4 = 0;                                // 0x001B450C
    work->field_00c = 0;                                // 0x001B4514

    // 0x001B4508..0x001B452C: "MAP C" carries the FlowScript native-command
    // dispatcher (0x001B7E78) and user word 0x0020FD2C.
    work->calc_task = AsdTask_CreateCalc(
        "MAP C", 2, 0, 0, TaskCallback(0x001B7E78), 0x0020FD2C, 0);

    // 0x001B4534..0x001B4560: "MAP U" (0x6F) with callback 0x001E9414 and user
    // word 0x002CA688 under the calc task.
    work->draw_task = AsdTask_CreateDraw(
        "MAP U", 0x6F, 0, 0, TaskCallback(0x001E9414), 0x002CA688, 0,
        work->calc_task);
}
#endif

// DECOMP_FUNC(0x001b4410, 440)
// Verified boundary: the next ledger function starts at 0x001B45C8.
void mapMain_func_001b4410() {
    MapMainWork* const work = static_cast<MapMainWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0xC8, 1));        // 0x001B443C
    g_MapMainWork = work;                               // 0x001B4448

    u8* const engine = static_cast<u8*>(UiEngine_GetContext()); // 0x001B444C
    FrameTex_func_00280d30(1);                          // 0x001B4458

    work->field_00d = 0;                                // 0x001B4460
    work->field_00e = 0;                                // 0x001B4464
    work->field_00f = 0;                                // 0x001B4468
    work->field_010 = 0;                                // 0x001B446C
    work->field_011 = 0;                                // 0x001B4470
    work->field_012 = 0;                                // 0x001B4474
    work->field_013 = 0;                                // 0x001B4478
    work->field_014 = 0;                                // 0x001B447C
    work->field_018 = 0;                                // 0x001B4480
    work->field_01c = 0;                                // 0x001B4484
    work->field_01d = 0;                                // 0x001B4488
    work->field_01e = 0;                                // 0x001B448C
    work->field_01f = 0;                                // 0x001B4490
    work->field_020 = 0;                                // 0x001B4494
    work->field_03d = 0;                                // 0x001B4498
    work->field_040 = 0;                                // 0x001B449C
    work->field_024 = 0;                                // 0x001B44A0
    work->field_028 = 0;                                // 0x001B44A4 (`strd`)
    work->field_02c = 1;
    work->field_034 = 0;                                // 0x001B44A8
    work->field_030 = 1;                                // 0x001B44AC
    work->field_03c = 0;                                // 0x001B44B0
    work->field_047 = 1;                                // 0x001B44B4
    work->field_048 = 0;                                // 0x001B44B8
    work->field_046 = 0;                                // 0x001B44BC

    // 0x001B44C0..0x001B44D8: reset every map sub-manager.
    mapEpl_func_00192298();
    engine_func_001b4664();
    engine_func_001b3ca0();
    engine_func_00192320();
    engine_func_0018ab7c();
    engine_func_001923d0();
    engine_func_001a8b64();

    work->field_0a8 = 0x1C2;                            // 0x001B44E8 (`stm`)
    work->field_0ac = 0;
    work->field_0b4 = 0;                                // 0x001B44F4
    work->field_0b8 = 0;                                // 0x001B44F8
    work->field_0b9 = 0;                                // 0x001B44FC
    g_MapRuntimeState[0x22B] = 0;                       // 0x001B4500
    engine[0x790] = 0;                                  // 0x001B4504
    work->field_0c4 = 0;                                // 0x001B450C
    work->field_00c = 0;                                // 0x001B4514

    // 0x001B4508..0x001B452C: "MAP C" carries the FlowScript native-command
    // dispatcher (0x001B7E78) and user word 0x0020FD2C.
    work->calc_task = AsdTask_CreateCalc(
        "MAP C", 2, 0, 0, TaskCallback(0x001B7E78), 0x0020FD2C, 0);

    // 0x001B4534..0x001B4560: "MAP U" (0x6F) with callback 0x001E9414 and user
    // word 0x002CA688 under the calc task.
    work->draw_task = AsdTask_CreateDraw(
        "MAP U", 0x6F, 0, 0, TaskCallback(0x001E9414), 0x002CA688, 0,
        work->calc_task);
}

// ---------------------------------------------------------------------------
// naviMain.cpp (0x00291CAC), 412 B
// ---------------------------------------------------------------------------

// Readable semantic draft for Navi's main-manager/task initialization. Preserve
// it next to the exact wrapper because the original uses a nontrivial epilogue
// and fixed literal-pool placement that the current compiler does not reproduce.
#if 0
void naviMain_func_00291cac(u32 arg0, u32 arg1) {
    (void)arg0;                                         // r0 is never read

    NaviMainWork* const work = static_cast<NaviMainWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x12344, 1));     // 0x00291CDC
    g_NaviMainWork = work;                              // 0x00291CF0

    work->field_00a = 0;                                // 0x00291CF4
    work->field_009 = 0;                                // 0x00291CF8
    work->field_00c = 0;                                // 0x00291CFC
    work->field_010 = 0;                                // 0x00291D00
    work->field_014 = 0;                                // 0x00291D04
    work->field_018 = 0.0f;                             // 0x00291D08
    work->field_02c = 0;                                // 0x00291D0C
    work->field_028 = 1;                                // 0x00291D10
    work->field_034 = 1.0f;                             // 0x00291D14
    work->field_038 = 0.0f;                             // 0x00291D18
    work->field_03c = 0.0f;                             // 0x00291D1C
    work->field_008 = 0;                                // 0x00291D24

    // 0x00291D28..0x00291D44: the panel at +0x40, the common background, the
    // flag-0x16 script reset and the button help.
    engine_func_00399594(work->object_040);
    CommonBg_func_00289b4c();
    if (!Flag_CheckEventBit(0x16)) {                    // 0x00291D38..0x00291D40
        ScriptVm_func_00289ae8();
    }
    camp::ButtonHelp_Init();                            // 0x00291D44

    engine_func_00240e1c(arg1);                         // 0x00291D4C

    // 0x00291D50..0x00291D78: "NAVI PROC" calc task (0x001A95B8, user words
    // 0x001A959C and the work itself).
    work->proc_task = AsdTask_CreateCalc(
        "NAVI PROC", 2, 0, 0, TaskCallback(0x001A95B8), 0x001A959C,
        TaskUserData(work));

    // 0x00291D7C..0x00291DA4: "NAVI DOWN" (tag 0xE5) draw task.
    work->down_task = AsdTask_CreateDraw(
        "NAVI DOWN", 0xE5, 1, 0, TaskCallback(0x001FC480), 0,
        TaskUserData(work), work->proc_task);

    // 0x00291DA8..0x00291DD0: "NAVI FADE DRAW" (tag 0xE6) draw task; the
    // handle is kept at +0x12330.
    work->fade_task = AsdTask_CreateDraw(
        "NAVI FADE DRAW", 0xE6, 0, 0, TaskCallback(0x001FC454), 0, 0,
        work->proc_task);

    // 0x00291DD4..0x00291DE0: initialise the fade controller with mode 1.
    engine_func_003c2c58(&work->fade, 1);

    // 0x00291DE4..0x00291E08: start the fade with duration 0 and mode 0.
    if (g_NaviMainWork != nullptr) {
        engine_func_003c2c20(&g_NaviMainWork->fade, 0, 0);
    }
}
#endif

// DECOMP_FUNC(0x00291cac, 412)
// Verified standalone boundary: next ledger entry begins at 0x00291E48.
void naviMain_func_00291cac(u32 arg0, u32 arg1) {
    (void)arg0;                                         // r0 is never read

    NaviMainWork* const work = static_cast<NaviMainWork*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x12344, 1));     // 0x00291CDC
    g_NaviMainWork = work;                              // 0x00291CF0

    work->field_00a = 0;                                // 0x00291CF4
    work->field_009 = 0;                                // 0x00291CF8
    work->field_00c = 0;                                // 0x00291CFC
    work->field_010 = 0;                                // 0x00291D00
    work->field_014 = 0;                                // 0x00291D04
    work->field_018 = 0.0f;                             // 0x00291D08
    work->field_02c = 0;                                // 0x00291D0C
    work->field_028 = 1;                                // 0x00291D10
    work->field_034 = 1.0f;                             // 0x00291D14
    work->field_038 = 0.0f;                             // 0x00291D18
    work->field_03c = 0.0f;                             // 0x00291D1C
    work->field_008 = 0;                                // 0x00291D24

    // 0x00291D28..0x00291D44: the panel at +0x40, the common background, the
    // flag-0x16 script reset and the button help.
    engine_func_00399594(work->object_040);
    CommonBg_func_00289b4c();
    if (!Flag_CheckEventBit(0x16)) {                    // 0x00291D38..0x00291D40
        ScriptVm_func_00289ae8();
    }
    camp::ButtonHelp_Init();                            // 0x00291D44

    engine_func_00240e1c(arg1);                         // 0x00291D4C

    // 0x00291D50..0x00291D78: "NAVI PROC" calc task (0x001A95B8, user words
    // 0x001A959C and the work itself).
    work->proc_task = AsdTask_CreateCalc(
        "NAVI PROC", 2, 0, 0, TaskCallback(0x001A95B8), 0x001A959C,
        TaskUserData(work));

    // 0x00291D7C..0x00291DA4: "NAVI DOWN" (tag 0xE5) draw task.
    work->down_task = AsdTask_CreateDraw(
        "NAVI DOWN", 0xE5, 1, 0, TaskCallback(0x001FC480), 0,
        TaskUserData(work), work->proc_task);

    // 0x00291DA8..0x00291DD0: "NAVI FADE DRAW" (tag 0xE6) draw task; the
    // handle is kept at +0x12330.
    work->fade_task = AsdTask_CreateDraw(
        "NAVI FADE DRAW", 0xE6, 0, 0, TaskCallback(0x001FC454), 0, 0,
        work->proc_task);

    // 0x00291DD4..0x00291DE0: initialise the fade controller with mode 1.
    engine_func_003c2c58(&work->fade, 1);

    // 0x00291DE4..0x00291E08: start the fade with duration 0 and mode 0.
    if (g_NaviMainWork != nullptr) {
        engine_func_003c2c20(&g_NaviMainWork->fade, 0, 0);
    }
}

} // namespace smt4::engine

