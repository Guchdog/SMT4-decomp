#include "engine/asd_scene.h"
#include "engine/asd_symbols.h"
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

extern "C" u32 __h18_call_00245478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245478"); // 0x00245478
extern "C" u32 __h18_call_002a5ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5ca4"); // 0x002a5ca4
extern "C" u32 __h18_call_002a6108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6108"); // 0x002a6108
extern "C" u32 __h18_call_002c3188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3188"); // 0x002c3188
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc
extern "C" u32 __h18_call_002c31d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31d8"); // 0x002c31d8
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0



extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0


namespace smt4::engine {

// ---------------------------------------------------------------------------
// Globals (addresses are the .bss locations used by the listing)
// ---------------------------------------------------------------------------

AsdCameraManager g_AsdCameraManager{};      // 0x0044EA58
AsdCameraDefaults g_AsdCameraDefaults{};    // 0x004D4924

// 0x00464C00 is not a zero-filled slot in the shipped image: the listing
// loads `slot = 0x004DAEA0` (`ldr r0,[r8]` at 0x0010E6B8) and
// `fogs = 0x00464C18` (`ldr r0,[sb,#4]` at 0x0010BE1C).  The slot storage
// itself is zero in .bss.
namespace {
AsdSceneSlot g_AsdSceneSlotStorage{};       // 0x004DAEA0 (.bss)
AsdSceneFog* g_AsdSceneFogStorage[2]{};     // 0x00464C18 (.data)
}
AsdSceneGlobals g_AsdScene{
    &g_AsdSceneSlotStorage,
    g_AsdSceneFogStorage,
};                                          // 0x00464C00 (.data)

AsdProcessPool g_AsdProcessPool{};          // 0x004E3CF4
AsdSequenceState g_AsdSequence{};           // 0x004E3F4C

// The array at 0x004C5830 holds five list heads: both 0x0028674C and
// 0x0032FF4C walk `r5` from 0 to 4 (`cmp r5,#5`, 0x00286824 / 0x0032FF80),
// and 0x0032FFA8 initialises exactly five 0x10-byte entries (0x0032FFC8-
// 0x00330010).
AsdTaskList g_AsdTaskLists[5]{};            // 0x004C5830

// ---------------------------------------------------------------------------
// Observed call targets (addresses are the branch targets in code.bin)
// ---------------------------------------------------------------------------

extern "C" {
    // AsdMemory (c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp)
    void  AsdMem_Zero(void* ptr, u32 size);                                 // 0x002c4b30
    void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);         // 0x002c4b84
    void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);    // 0x002c54f0
    void  AsdMem_Copy(void* dst, const void* src, u32 size);                // 0x002c5ff4

    // Resource database (AsdFile / AsdMemory)
    void* AsdRes_Create(void* desc, void* a1, void* a2, void* a3);          // 0x002c3188
    void* AsdRes_GetContext();                                              // 0x002c31bc
    void* AsdRes_GetDevice();                                               // 0x002c31d8
    u32   AsdRes_BuildKey(void* out);                                       // 0x002c2be8

    // Animation tracks (AsdModel.cpp family; signatures shared with
    // src/engine/asd_model.cpp)
    void* AsdAnim_CreateTrack(void* track, void* context);                  // 0x002a6108
    void  AsdAnim_SetupTrack(void* track, void* desc, void* a2, void* a3,
                             s32 flag);                                     // 0x002a5ca4
    s32   AsdScene_MatchTrack(void* owner, void* track);                    // 0x00245478

    // Camera projection helpers (AsdCamera.cpp)
    void  AsdCamera_InitProjection(void* projection, u32 mode);             // 0x002c2210
    void  AsdCamera_LookAt(void* projection, const f32* eye,
                           const f32* target, const f32* up);               // 0x002c20a8
    void  AsdCamera_SetPerspective(void* projection, u32 mode, f32 p0,
                                   f32 p1, f32 p2, f32 p3);                 // 0x002c1ffc

    // Scene resource constructors (AsdScene.cpp)
    void* AsdScene_CreateFogObject(const AsdSceneCreateDesc* desc,
                                   void* context);                          // 0x001203d8
    void* AsdScene_CreateNodeObject(const AsdSceneCreateDesc* desc,
                                    void* context);                         // 0x0011d8e4
    void* AsdScene_CreateEffectObject(const AsdSceneCreateDesc* desc,
                                      void* context);                       // 0x0011ff20
    void* AsdScene_CreateLightObject(const AsdSceneCreateDesc* desc,
                                     void* context);                        // 0x0012aaf4
    void* AsdScene_CreateEnvObject(const AsdSceneCreateDesc* desc,
                                   void* context);                          // 0x0012b3b0

    // Kernel helpers
    void* AsdGxCommandList_Create();                                        // 0x002c5d90
}

namespace {

// Mirrors `ldr rN,[base,#offset]!; addne base,base,rN` relative pointers.
u8* AsdRelPtr(u8* base, u32 offset) {
    if (base == nullptr) {
        return nullptr;
    }
    const u32 rel = *reinterpret_cast<const u32*>(base + offset);
    return rel != 0 ? base + offset + rel : nullptr;
}

// `ldr r0,[obj]; ldr r1,[r0,#8]; blx r1` -- the virtual type identifier.
void* AsdVtableType(void* object) {
    void** vtable = *reinterpret_cast<void***>(object);
    using GetTypeFn = void* (*)(void*);
    return reinterpret_cast<GetTypeFn>(vtable[2])(object);
}

// Walks the virtual type chain (`ldr r0,[r0]`) until `type` is reached.
void* AsdTypeMatch(void* object, u32 type) {
    if (object == nullptr) {
        return nullptr;
    }
    void* current = AsdVtableType(object);
    while (current != reinterpret_cast<void*>(static_cast<std::uintptr_t>(type))) {
        current = *reinterpret_cast<void**>(current);
        if (current == nullptr) {
            return nullptr;
        }
    }
    return object;
}

// `context->vtable[2](context, size, align)` -- the resource allocator used by
// 0x003102F4-0x00310310 for the 0x74-byte camera track.
void* AsdRes_AllocObject(void* context, u32 size, u32 align) {
    void** vtable = *reinterpret_cast<void***>(context);
    using AllocFn = void* (*)(void*, u32, u32);
    return reinterpret_cast<AllocFn>(vtable[2])(context, size, align);
}

AsdSceneCreateDesc MakeSceneCreateDesc() {
    AsdSceneCreateDesc desc{};
    desc.enabled = 1;   // 0x0010BDBC `strb r7,[sp,#8]`
    desc.visible = 1;   // 0x0010BDC4 `strb r7,[sp,#9]`
    desc.field_0c = 1;  // 0x0010BDC0 `strd r6,r7,[sp,#0x10]`
    return desc;
}

}
// DECOMP_FUNC(0x00105c50, 340)
 // namespace

// ===========================================================================
// AsdCamera.cpp
// ===========================================================================

// ---------------------------------------------------------------------------
// 0x00105C50 -- create the camera manager and its two projection blocks.
//
// Atlus source: c:\SMT4\XRD686\AsdSDK\Source\Gfx\Camera\AsdCamera.cpp
// Allocation: 0xA98 bytes (0x00105C6C), zero-filled (0x00105C94).
// Both projections are initialised identically except for the last argument
// of `engine_func_002c1ffc`: 1.6666666 for the first, 1.3333334 for the second
// (0x00105CD8 / 0x00105D14).
// ---------------------------------------------------------------------------

//
void* AsdCamera_func_00105c50(void* arg0) {
    u8* cam = static_cast<u8*>(reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c4b84u)(0x100u, 0x100u, 0u, 0xA98u, 1u));
    reinterpret_cast<void (*)(void*, u32)>(0x002c4b30u)(cam, 0xA98u);
    u8** state = reinterpret_cast<u8**>(0x0044ea58u);
    state[1] = cam;
    f32* base_vec = reinterpret_cast<f32*>(0x004d493cu);
    reinterpret_cast<void (*)(void*, u32)>(0x002c2210u)(cam + 0x88, 1u);
    reinterpret_cast<void (*)(void*, void*, void*, void*)>(0x002c20a8u)(cam + 0x88, base_vec - 6, base_vec - 3, base_vec);
    reinterpret_cast<void (*)(void*, u32, f32, f32, f32, f32)>(0x002c1ffcu)(cam + 0x88, 1u, 30.0f, 20.0f, 25600.0f, 1.6666666f);
    reinterpret_cast<void (*)(void*, u32)>(0x002c2210u)(cam + 0x590, 1u);
    reinterpret_cast<void (*)(void*, void*, void*, void*)>(0x002c20a8u)(cam + 0x590, base_vec - 6, base_vec - 3, base_vec);
    reinterpret_cast<void (*)(void*, u32, f32, f32, f32, f32)>(0x002c1ffcu)(cam + 0x590, 1u, 30.0f, 20.0f, 25600.0f, 1.3333334f);
    *reinterpret_cast<void**>(cam + 0x80) = cam + 0x88;
    *reinterpret_cast<void**>(cam + 0x84) = cam + 0x590;
    void* task = reinterpret_cast<void* (*)(const char*, void*, u32, u32, u32, u32, void*)>(0x002c5978u)(
        "CamManagerProc", arg0, 0u, 0u, 0x0010e508u, 0x0010e9ccu, state[1]);
    state[0] = static_cast<u8*>(task);
    return task;
}

// ---------------------------------------------------------------------------
// 0x00310124 -- bind one animation track per scene node to the camera.
//
// Atlus source: c:\SMT4\XRD686\AsdSDK\Source\Gfx\Camera\AsdCamera.cpp
// Outer traversal: `ldr r1,[r4,#0x48]!` resolves the entry list at
// (scene + 0x48 + rel), skips its 0x1C-byte prefix and walks `[scene+0x44]`
// entries of 0x10 bytes (0x00310160-0x003101B4, advance at 0x003103E0).
// Inner traversal: (scene + 0x80 + rel) + index*0x10, then the pre-indexed
// `ldr r1,[r0,#0x28]!` resolves the node at +0x28 (0x003102AC-0x003102D4).
// ---------------------------------------------------------------------------

// Readable semantic draft for loading camera animation objects and binding
// their node tracks. Preserve its pointer-chain and VFP notes beside the exact
// ARM wrapper because the source compiler does not reproduce the original pool
// and register allocation layout.
#if 0
AsdCameraAnim* AsdCamera_func_00310124(AsdCameraScene* scene) {
    AsdCameraAnim* anim = static_cast<AsdCameraAnim*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, 0x18, 1));   // 0x00310158

    // `ldr r1,[r4,#0x48]; add r0,r4,#0x48; ... addne r0,r0,#0x1c`
    u8* entry = nullptr;
    if (scene->entry_rel != 0) {
        entry = reinterpret_cast<u8*>(scene) + 0x48 + scene->entry_rel + 0x1C;
    }
    // `add r1,r0,r1,lsl #4` -- when the relative pointer is absent the listing
    // still uses the raw count*16 value as the limit (0x00310188).
    u8* end = entry != nullptr
        ? entry + scene->entry_count * 0x10u
        : reinterpret_cast<u8*>(
              static_cast<std::uintptr_t>(scene->entry_count) * 0x10u);

    anim->scene = scene;                                // 0x00310198

    while (entry != end) {
        // `ldr r1,[r0,#0xc]!` -- effective offset entry+0x0C.
        u8* source = AsdRelPtr(entry, 0x0C);

        void* context = AsdRes_GetContext();            // 0x003101B4
        void* device = AsdRes_GetDevice();              // 0x003101C0

        // Descriptor image at sp+0x28 (0x003101D4-0x00310200).
        AsdCameraCreateDesc desc{};
        desc.source = source;
        desc.field_04 = 1;
        desc.field_08 = 8;
        desc.field_0c = 4;
        desc.field_1c = 4;
        desc.field_24 = 1;

        void* created = AsdRes_Create(                  // 0x00310204
            &desc, context, device,
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(4)));

        // Type-id checks against 0x0044E858 (0x00310208-0x00310238) and
        // 0x0044E820 (0x0031023C-0x00310274).
        anim->object_44E858 = AsdTypeMatch(created, 0x0044E858);
        anim->object_44E820 = AsdTypeMatch(anim->object_44E858, 0x0044E820);

        // 0x00310284 `ldr sb,[r8,#0x268]` has no null test: a failed
        // 0x0044E820 cast faults on the original hardware as well.
        AsdCameraAnimOwner* owner = static_cast<AsdCameraAnimOwner*>(
            anim->object_44E820);
        AsdCameraAnimSource* anim_source = owner->source;
        const s32 node_count = scene->node_count;       // 0x00310288

        if (anim_source != nullptr) {
            const f32 duration = anim_source->clip->duration;    // 0x003102A0
            // `cmp fp,#0; ble` -- the clip is read before the count test.
            for (s32 index = 0; index < node_count; ++index) {
                // `ldr r1,[r0,#0x80]!` then `ldr r1,[r0,#0x28]!`
                // (0x003102AC-0x003102D4); effective node offset +0x28.
                u8* node = nullptr;
                if (scene->node_rel != 0) {
                    u8* table = reinterpret_cast<u8*>(scene) + 0x80 +
                                scene->node_rel + index * 0x10u;
                    node = AsdRelPtr(table, 0x28);
                }

                AsdCameraTrackDesc track_desc{};        // 0x003102D8-0x003102F0
                track_desc.source = node;
                track_desc.time = duration;
                track_desc.field_08 = 0x40;
                track_desc.field_0c = 1;

                void* context_now = AsdRes_GetContext(); // 0x003102F4
                void* track_memory = AsdRes_AllocObject(context_now, 0x74, 4); // 0x00310310

                AsdCameraTrack* track = nullptr;
                if (track_memory != nullptr) {
                    track = static_cast<AsdCameraTrack*>(
                        AsdAnim_CreateTrack(track_memory, context_now)); // 0x00310320
                    // `ldrd r2,r3,[sp,#0x34]` passes the raw +0x04/+0x08
                    // descriptor words; the fifth argument is byte +0x0C.
                    AsdAnim_SetupTrack(
                        track, &track_desc,
                        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                            *reinterpret_cast<const u32*>(&track_desc.time))),
                        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x40)),
                        track_desc.field_0c);           // 0x0031033C
                }

                anim->track = track;                    // 0x00310340

                // `ldr r0,[r4]; ldr r2,[r0,#0xc]; blx r2` -- vtable slot 3.
                void** track_vtable = *reinterpret_cast<void***>(track);
                using BindFn = void (*)(void*, void*);
                reinterpret_cast<BindFn>(track_vtable[3])(track, anim_source); // 0x00310354

                // 0x0031035C-0x00310384: param_a/param_b (track+0x44/+0x48),
                // argument track+0x50, third float 0.0, then shift the track's
                // current value into previous and store the returned value.
                AsdCameraTrack* live =
                    static_cast<AsdCameraTrack*>(anim->track);
                const f32 value = live->evaluate(live->evaluate_arg,
                                                 live->param_a, live->param_b,
                                                 0.0f);
                const f32 previous = live->current;
                live->previous = previous;
                live->current = value;
                live->field_58 = 1;

                if (AsdScene_MatchTrack(anim->object_44E820, live) != 0) { // 0x00310394
                    // 0x003103A4-0x003103C8: grid descriptor at +0x28, cells at
                    // +0x1C, index 0, written only when count and rows are > 0.
                    u8* grid = *reinterpret_cast<u8**>(
                        reinterpret_cast<u8*>(anim->object_44E820) + 0x28);
                    // 0x003103B4: `sub r1,r1,r0` then `asr r1,r1,#2` -- the
                    // difference is signed, so the shift is arithmetic.
                    const s32 count =
                        (static_cast<s32>(*reinterpret_cast<u32*>(grid + 0x10)) -
                         static_cast<s32>(*reinterpret_cast<u32*>(grid + 0x0C))) >> 2;
                    const s32 rows = *reinterpret_cast<s32*>(grid + 0x28);
                    if (count > 0 && rows > 0) {
                        void** cells = *reinterpret_cast<void***>(grid + 0x1C);
                        cells[0] = live;
                    }
                }
            }
        }

        entry += 0x10;                                  // 0x003103E0
    }

    return anim;                                        // 0x003103F4
}
#endif

// DECOMP_FUNC(0x00310124, 804)
// Verified standalone boundary: next ledger function begins at 0x00310448.
extern "C" u32 __h18_lift_00310124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdCamera_func_00310124");
extern "C" u32 __h18_lift_00310124(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r4 = r0;
    r0 = (0x310134u) + (0x2d0u);
    r1 = 0x481u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x54u);
    r0 = r0;
    r10 = 0x1u;
    r1 = 0x100u;
    r3 = 0x18u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r4 + 0x48u));
    r6 = r0;
    r0 = (r4) + (0x48u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((r4 + 0x44u));
    r2 = 0x0u;
    if (Z) { r0 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1cu); }
    r1 = (r0) + ((r1 << 4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r1);
    if (!Z) { s[17] = 0x0u; }
    _cfg_wr32((r6 + 0x10u), r4);
    _cfg_wr32((sp + 0x8u), r0);
    if (Z) { goto L_003103f0; }
L_003101a4:;
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r1) + (r0); }
    if (Z) { r4 = 0x0u; }
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r12 = 0x8u;
    r1 = (sp) + (0x34u);
    r7 = 0x0u;
    r3 = 0x4u;
    _cfg_wr8((sp + 0x2cu), r10);
    _cfg_wr32((sp + 0x30u), r12);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = r0;
    _cfg_wr32((sp + 0x3cu), r7);
    r0 = (sp) + (0x28u);
    r1 = r5;
    _cfg_wr32((sp + 0x40u), r7);
    _cfg_wr32((sp + 0x48u), r7);
    _cfg_wr8((sp + 0x4cu), r10);
    _cfg_wr32((sp + 0x44u), r3);
    _cfg_wr32((sp + 0x28u), r4);
    r0 = __h18_call_002c3188(r0, r1, r2, r3);
    r5 = 0x44e858u;
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00310238; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00310224:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0031023c; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00310224; }
L_00310238:;
    r4 = r7;
L_0031023c:;
    r5 = 0x44e820u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00310274; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00310258:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00310268; }
    r8 = r4;
    goto L_00310278;
L_00310268:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00310258; }
L_00310274:;
    r8 = r7;
L_00310278:;
    _cfg_wr32((r6 + 0xcu), r4);
    _cfg_wr32((r6 + 0x8u), r8);
    r0 = _cfg_rd32((sp + 0x20u));
    r9 = _cfg_rd32((r8 + 0x268u));
    r11 = _cfg_rd32((r0 + 0x7cu));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003103d8; }
    r0 = _cfg_rd32((r9 + 0x8u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    s[16] = _cfg_rd32((r0 + 0x10u));
    if (Z || (N != V)) { goto L_003103d8; }
L_003102a8:;
    r0 = _cfg_rd32((sp + 0x20u));
    { u32 _a = (r0 + 0x80u); u32 _wb = (r0 + 0x80u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003102d8; }
    r0 = (r0) + ((r5 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
L_003102d8:;
    r1 = 0x40u;
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x38u), r1);
    _cfg_wr32((sp + 0x34u), s[16]);
    r7 = (sp) + (0x30u);
    r4 = 0x0u;
    _cfg_wr8((sp + 0x3cu), r10);
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x74u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(sp);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00310340; }
    r1 = _cfg_rd32(sp);
    r0 = __h18_call_002a6108(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8s((sp + 0x3cu));
    r1 = r7;
    _cfg_wr32(sp, r0);
    r0 = r4;
    { u32 _a = (sp + 0x34u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a5ca4(r0, r1, r2, r3);
L_00310340:;
    _cfg_wr32((r6 + 0x4u), r4);
    r0 = _cfg_rd32(r4);
    r1 = r9;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r7 = _cfg_rd32((r6 + 0x4u));
    s[2] = s[17];
    r1 = (r7) + (0x44u);
    r0 = _cfg_rd32((r7 + 0x50u));
    r4 = (r7) + (0x30u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr8((r7 + 0x58u), r10);
    r4 = _cfg_rd32((r6 + 0x4u));
    r0 = r8;
    r1 = r4;
    r0 = __h18_call_00245478(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003103cc; }
    r0 = _cfg_rd32((r8 + 0x28u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) - (r2);
    r1 = _cfg_asr32(r1, 2u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = _cfg_rd32((r0 + 0x28u)); }
    if (!Z && (N == V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = _cfg_rd32((r0 + 0x1cu)); }
    if (!Z && (N == V)) { _cfg_wr32(r0, r4); }
L_003103cc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r11, N, Z, C, V);
    if (N != V) { goto L_003102a8; }
L_003103d8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (0x10u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x8u), r0);
    if (!Z) { goto L_003101a4; }
L_003103f0:;
    sp = (sp) + (0x54u);
    r0 = r6;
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
// DECOMP_FUNC(0x0010bd34, 300)


// ===========================================================================
// AsdScene.cpp
// ===========================================================================

// ---------------------------------------------------------------------------
// 0x0010BD34 -- create the two fog records and register them at
// 0x00464C04 (`ldr r0,[sb,#4]`, 0x0010BE1C).
//
// Allocation: 0x10 bytes (0x0010BD80).  Data block values: 0.3/0.3/0.5/1.0 at
// +0xB4..+0xC0, parameter block {3, 100.0, 5000.0, 10.0} (0x0010BE00-0x0010BE18).
// ---------------------------------------------------------------------------

//
void AsdScene_func_0010bd34() {
    u8*** table = reinterpret_cast<u8***>(0x00464c00u);
    for (s32 i = 0; i < 2; ++i) {
        u8* entry = static_cast<u8*>(reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c54f0u)(0x100u, 0x100u, 0u, 0x10u, 1u));
        *reinterpret_cast<u32*>(entry + 0x00) = 0;
        *reinterpret_cast<u32*>(entry + 0x04) = 0;
        *reinterpret_cast<u32*>(entry + 0x08) = 0;
        *reinterpret_cast<u32*>(entry + 0x0C) = 0;
        entry[0] = 0;
        entry[1] = 0;
        void* dev = reinterpret_cast<void* (*)()>(0x002c31bcu)();
        struct { u8 a, b; u16 pad; u32 c, d, e; } desc{1, 1, 0, 0, 0, 1};
        u8* obj = static_cast<u8*>(reinterpret_cast<void* (*)(void*, void*)>(0x001203d8u)(&desc, dev));
        *reinterpret_cast<u8**>(entry + 0x04) = obj;
        u8* inner = *reinterpret_cast<u8**>(obj + 0x08);
        *reinterpret_cast<u8**>(entry + 0x08) = inner;
        f32* vec = reinterpret_cast<f32*>(inner + 0xB4);
        vec[0] = 0.3f;
        vec[1] = 0.3f;
        vec[2] = 0.5f;
        vec[3] = 1.0f;
        s32 rel = *reinterpret_cast<s32*>(inner + 0xC8);
        u8* fog = (rel != 0) ? (inner + 0xC8 + rel) : nullptr;
        *reinterpret_cast<u8**>(entry + 0x0C) = fog;
        *reinterpret_cast<u32*>(fog + 0x00) = 3;
        *reinterpret_cast<f32*>(fog + 0x0C) = 10.0f;
        *reinterpret_cast<f32*>(fog + 0x04) = 100.0f;
        *reinterpret_cast<f32*>(fog + 0x08) = 5000.0f;
        table[1][i] = entry;
    }
}
// DECOMP_FUNC(0x0010e5f0, 476)


// ---------------------------------------------------------------------------
// 0x0010E5F0 -- create the two scene slots (node, effect, light, environment).
//
// Allocation: 0x0C bytes per record (0x0010E64C).  Node colour
// 0.2/0.2/0.2/1.0 plus `AsdRes_BuildKey` at +0xC8 (0x0010E694-0x0010E6B4);
// effect colour 0.1/0.0/0.0/1.0, 0.9/0.9/1.0/1.0 at +0xC8, 0.0/1.0/0.0/0.5
// at +0xD8 (0x0010E728-0x0010E764).
// ---------------------------------------------------------------------------

//
void AsdScene_func_0010e5f0() {
    u8*** table = reinterpret_cast<u8***>(0x00464c00u);
    for (s32 i = 0; i < 2; ++i) {
        u8* a = static_cast<u8*>(reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c54f0u)(0x100u, 0x100u, 0u, 0x0Cu, 1u));
        *reinterpret_cast<s32*>(a + 0x00) = -1;
        *reinterpret_cast<u32*>(a + 0x04) = 0;
        *reinterpret_cast<u32*>(a + 0x08) = 0;
        void* dev = reinterpret_cast<void* (*)()>(0x002c31bcu)();
        struct { u8 a, b; u16 pad; u32 c, d, e; } desc{1, 1, 0, 0, 0, 1};
        u8* obj = static_cast<u8*>(reinterpret_cast<void* (*)(void*, void*)>(0x0011d8e4u)(&desc, dev));
        *reinterpret_cast<u8**>(a + 0x04) = obj;
        u8* inner = *reinterpret_cast<u8**>(obj + 0x08);
        *reinterpret_cast<u8**>(a + 0x08) = inner;
        f32* col = reinterpret_cast<f32*>(inner + 0xB8);
        col[0] = 0.2f; col[1] = 0.2f; col[2] = 0.2f; col[3] = 1.0f;
        *reinterpret_cast<u32*>(inner + 0xC8) = reinterpret_cast<u32 (*)(const f32*)>(0x002c2be8u)(col);
        table[0][i] = a;

        u8* b = static_cast<u8*>(reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c54f0u)(0x100u, 0x100u, 0u, 0x0Cu, 1u));
        *reinterpret_cast<s32*>(b + 0x00) = -1;
        *reinterpret_cast<u32*>(b + 0x04) = 0;
        *reinterpret_cast<u32*>(b + 0x08) = 0;
        dev = reinterpret_cast<void* (*)()>(0x002c31bcu)();
        u8* obj2 = static_cast<u8*>(reinterpret_cast<void* (*)(void*, void*)>(0x0011ff20u)(&desc, dev));
        *reinterpret_cast<u8**>(b + 0x04) = obj2;
        u8* in2 = *reinterpret_cast<u8**>(obj2 + 0x08);
        *reinterpret_cast<u8**>(b + 0x08) = in2;
        f32* c8 = reinterpret_cast<f32*>(in2 + 0xC8);
        c8[0] = 0.9f; c8[1] = 0.9f; c8[2] = 1.0f; c8[3] = 1.0f;
        f32* b8 = reinterpret_cast<f32*>(in2 + 0xB8);
        b8[0] = 0.1f; b8[1] = 0.0f; b8[2] = 0.0f; b8[3] = 1.0f;
        f32* d8 = reinterpret_cast<f32*>(in2 + 0xD8);
        d8[0] = 0.0f; d8[1] = 1.0f; d8[2] = 0.0f; d8[3] = 0.5f;
        table[0][i + 2] = b;
        table[0][i + 4] = static_cast<u8*>(AsdScene_func_001186b4());
        table[0][i + 6] = static_cast<u8*>(AsdScene_func_00118c7c());
    }
}
// DECOMP_FUNC(0x001186b4, 388)


// ---------------------------------------------------------------------------
// 0x001186B4 -- create one light record.
//
// Allocation: 0x0C bytes (0x001186E0).  Data block at +0xB8 holds kind 2
// (0x00118734); +0x48..+0x50 hold 0.0/15.0/5.0 (0x0011874C-0x00118758);
// +0xBC..+0xC8 hold 0.2/0.2/0.2/1.0, +0xCC..+0xD8 hold 1.0 x4,
// +0xE8..+0xF0 hold 0.01/0.001/0.0001, +0xF4..+0xFC hold 1.0/1.0/pi/2, and
// +0xDC..+0xE4 hold 0.0/0.0/-1.0.
// ---------------------------------------------------------------------------

//
void* AsdScene_func_001186b4() {
    u8* entry = static_cast<u8*>(reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c54f0u)(0x100u, 0x100u, 0u, 0x0Cu, 1u));
    *reinterpret_cast<s32*>(entry + 0x00) = -1;
    *reinterpret_cast<u32*>(entry + 0x04) = 0;
    *reinterpret_cast<u32*>(entry + 0x08) = 0;
    void* dev = reinterpret_cast<void* (*)()>(0x002c31bcu)();
    struct { u8 a, b; u16 pad; u32 c, d, e; } desc{1, 1, 0, 0, 0, 1};
    u8* obj = static_cast<u8*>(reinterpret_cast<void* (*)(void*, void*)>(0x0012aaf4u)(&desc, dev));
    *reinterpret_cast<u8**>(entry + 0x04) = obj;
    u8* inner = *reinterpret_cast<u8**>(obj + 0x08);
    *reinterpret_cast<u8**>(entry + 0x08) = inner;
    *reinterpret_cast<u32*>(inner + 0xB8) = 2;
    *reinterpret_cast<f32*>(inner + 0x48) = 0.0f;
    *reinterpret_cast<f32*>(inner + 0x4C) = 15.0f;
    *reinterpret_cast<f32*>(inner + 0x50) = 5.0f;
    f32* bc = reinterpret_cast<f32*>(inner + 0xBC);
    bc[0] = 0.2f; bc[1] = 0.2f; bc[2] = 0.2f; bc[3] = 1.0f;
    f32* cc = reinterpret_cast<f32*>(inner + 0xCC);
    cc[0] = 1.0f; cc[1] = 1.0f; cc[2] = 1.0f; cc[3] = 1.0f;
    *reinterpret_cast<f32*>(inner + 0xE8) = 0.01f;
    *reinterpret_cast<f32*>(inner + 0xEC) = 0.001f;
    *reinterpret_cast<f32*>(inner + 0xF0) = 0.0001f;
    *reinterpret_cast<f32*>(inner + 0xF4) = 1.0f;
    *reinterpret_cast<f32*>(inner + 0xF8) = 1.0f;
    *reinterpret_cast<f32*>(inner + 0xFC) = 1.5707964f;
    *reinterpret_cast<f32*>(inner + 0xDC) = 0.0f;
    *reinterpret_cast<f32*>(inner + 0xE0) = 0.0f;
    *reinterpret_cast<f32*>(inner + 0xE4) = -1.0f;
    return entry;
}
// DECOMP_FUNC(0x00118c7c, 448)


// ---------------------------------------------------------------------------
// 0x00118C7C -- create one environment-light record.
//
// Allocation: 0x0C bytes (0x00118CAC).  Direction (-0.40824828, -0.81649655,
// -0.40824828) at +0x10C..+0x114 (0x00118D10); key at +0xFC/+0x100/+0x104/
// +0x108 for the four colour blocks (0x00118D48, 0x00118D7C, 0x00118DAC,
// 0x00118DDC).
// ---------------------------------------------------------------------------

//
void* AsdScene_func_00118c7c() {
    u8* entry = static_cast<u8*>(reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c54f0u)(0x100u, 0x100u, 0u, 0x0Cu, 1u));
    *reinterpret_cast<s32*>(entry + 0x00) = -1;
    *reinterpret_cast<u32*>(entry + 0x04) = 0;
    *reinterpret_cast<u32*>(entry + 0x08) = 0;
    void* dev = reinterpret_cast<void* (*)()>(0x002c31bcu)();
    struct { u8 a, b; u16 pad; u32 c, d, e; } desc{1, 1, 0, 0, 0, 1};
    u8* obj = static_cast<u8*>(reinterpret_cast<void* (*)(void*, void*)>(0x0012b3b0u)(&desc, dev));
    *reinterpret_cast<u8**>(entry + 0x04) = obj;
    u8* inner = *reinterpret_cast<u8**>(obj + 0x08);
    *reinterpret_cast<u8**>(entry + 0x08) = inner;
    *reinterpret_cast<u32*>(inner + 0xB8) = 0;
    *reinterpret_cast<f32*>(inner + 0x10C) = -0.4082483f;
    *reinterpret_cast<f32*>(inner + 0x110) = -0.8164966f;
    *reinterpret_cast<f32*>(inner + 0x114) = -0.4082483f;
    f32* bc = reinterpret_cast<f32*>(inner + 0xBC);
    bc[0] = 0.2f; bc[1] = 0.2f; bc[2] = 0.2f; bc[3] = 1.0f;
    *reinterpret_cast<u32*>(inner + 0xFC) = reinterpret_cast<u32 (*)(const f32*)>(0x002c2be8u)(bc);
    f32* cc = reinterpret_cast<f32*>(inner + 0xCC);
    cc[0] = 1.0f; cc[1] = 1.0f; cc[2] = 1.0f; cc[3] = 1.0f;
    *reinterpret_cast<u32*>(inner + 0x100) = reinterpret_cast<u32 (*)(const f32*)>(0x002c2be8u)(cc);
    f32* dc = reinterpret_cast<f32*>(inner + 0xDC);
    dc[0] = 0.8f; dc[1] = 0.8f; dc[2] = 0.8f; dc[3] = 1.0f;
    *reinterpret_cast<u32*>(inner + 0x104) = reinterpret_cast<u32 (*)(const f32*)>(0x002c2be8u)(dc);
    f32* ec = reinterpret_cast<f32*>(inner + 0xEC);
    ec[0] = 0.8f; ec[1] = 0.8f; ec[2] = 0.8f; ec[3] = 1.0f;
    *reinterpret_cast<u32*>(inner + 0x108) = reinterpret_cast<u32 (*)(const f32*)>(0x002c2be8u)(ec);
    return entry;
}

// ---------------------------------------------------------------------------
// 0x002CB788 -- create one scene node record (the same node image built by
// 0x0010E5F0, without registering it in a slot).
//
// Allocation: 0x0C bytes (0x002CB7B4).  Colour 0.2/0.2/0.2/1.0 at
// +0xB8..+0xC4 and `AsdRes_BuildKey` at +0xC8 (0x002CB808-0x002CB830).
// ---------------------------------------------------------------------------

// DECOMP_FUNC(0x002cb788, 204)
void* AsdScene_func_002cb788() {
    AsdSceneObject* node = static_cast<AsdSceneObject*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, 0x0C, 1));        // 0x002CB7B4
    node->index = -1;                                        // 0x002CB7C8
    node->object = nullptr;
    node->data = nullptr;

    const AsdSceneCreateDesc desc = MakeSceneCreateDesc();
    void* context = AsdRes_GetContext();                     // 0x002CB7D0
    void* object = AsdScene_CreateNodeObject(&desc, context); // 0x002CB7F0
    node->object = object;                                   // 0x002CB7F4

    AsdSceneNodeData* data = static_cast<AsdSceneNodeData*>(
        *reinterpret_cast<void**>(reinterpret_cast<u8*>(object) + 0x08));
    node->data = data;                                       // 0x002CB804

    data->color_r = 0.2f;                                    // 0x002CB80C
    data->color_g = 0.2f;
    data->color_b = 0.2f;
    data->color_a = 1.0f;
    data->key = AsdRes_BuildKey(&data->color_r);             // 0x002CB824

    return node;                                             // 0x002CB838
}

// DECOMP_FUNC(0x00102e80, 152)


// ===========================================================================
// AsdProcess.cpp
// ===========================================================================

// ---------------------------------------------------------------------------
// 0x00102E80 -- initialise the process pool.
//
// The ROM fills `0x004E3D0C` with byte 1, then allocates `count * 8` bytes
// with arguments `(0x100, 0x100, 0, count * 8, 1)`. It stores the bucket
// count and pointer, sets `next_id` to 1, and returns the pointer in r0. The
// literal pool also contains the ROM's AsdProcess.cpp path and line value;
// retain those bytes even though the setup registers are overwritten before
// the allocator call.
// ---------------------------------------------------------------------------

//
void* AsdProcess_func_00102e80(u32 count) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002c4450u)(reinterpret_cast<void*>(0x004e3d0cu), 0x200u, 1u);
    u8* proc = reinterpret_cast<u8*>(0x004e3cf4u);
    *reinterpret_cast<u32*>(proc + 0x04) = count;
    void* buf = reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c4b84u)(0x100u, 0x100u, 0u, count << 3, 1u);
    *reinterpret_cast<void**>(proc + 0x00) = buf;
    *reinterpret_cast<u32*>(proc + 0x14) = 1u;
    return reinterpret_cast<void*>(1u);
}

// ---------------------------------------------------------------------------
// 0x00118488 -- create and link one process node.
//
// Arguments follow the AAPCS layout observed at 0x001184A0-0x001184AC:
//   r0 = name, r1 = bucket, r2 = field_34, r3 = field_36,
//   [sp+0..0xC] = four floats, [sp+0x10] = parent handle (r6 at 0x001184A4).
// The two halfwords reach +0x34/+0x36 through the saved r2/r3 image at
// 0x00118598 (`add r3,sp,#0x1c; ldm r3,{r0,r2}`).
// Allocation: 0xA4 bytes (0x001184BC).
//
// Unique id: 0x00118530-0x00118580 increments `next_id`, wraps to 1 at
// 0x000FFFFF and restarts the bucket scan whenever an existing node matches.
// List insertion happens only for state values 1..5 (jump table at
// 0x001185F4: case 0 and the default both target 0x0011863C, cases 1-5 target
// 0x0011860C).
// ---------------------------------------------------------------------------

// DECOMP_FUNC(0x00118488, 556)
__attribute__((pcs("aapcs"))) u32 AsdProcess_func_00118488(const char* name, u32 bucket, u16 field_34,
                             u16 field_36, f32 field_38, f32 field_3c,
                             f32 field_40, f32 field_48, u32 parent) {
    AsdProcessNode* node = static_cast<AsdProcessNode*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0xA4, 1));             // 0x001184CC
    if (node == nullptr) {
        return 0;                                            // 0x001184D4
    }

    u8* raw = reinterpret_cast<u8*>(node);
    u32 index = 0;
    node->name_hash = 0;                                     // 0x001184E0
    for (;;) {
        const s8 character = static_cast<s8>(name[index]);
        raw[index] = static_cast<u8>(character);             // 0x00118504
        if (character == 0) {
            break;
        }
        if (index >= 0x18) {
            break;
        }
        node->name_hash += character;                        // 0x001184F8
        ++index;
    }

    node->bucket = bucket;                                   // 0x00118518
    raw[0x17] = 0;                                           // 0x0011851C
    node->state = 1;                                         // 0x00118520

    // Pick the next unused id (0x00118530-0x00118580).
    for (;;) {
        u32 candidate = g_AsdProcessPool.next_id + 1;
        if (candidate >= 0xFFFFFu) {
            candidate = 1;                                   // 0x00118544
        }
        g_AsdProcessPool.next_id = candidate;

        bool used = false;
        for (s32 slot = 0; slot < g_AsdProcessPool.bucket_count && !used; ++slot) {
            u8* bucket_base = reinterpret_cast<u8*>(g_AsdProcessPool.buckets) +
                              static_cast<u32>(slot) * 8u;
            for (AsdProcessNode* item = *reinterpret_cast<AsdProcessNode**>(bucket_base);
                 item != nullptr; item = item->next) {
                if (item->id == candidate) {                 // 0x00118564
                    used = true;
                    break;
                }
            }
        }
        if (!used) {
            break;
        }
    }

    const u32 id = g_AsdProcessPool.next_id;                 // 0x00118548
    node->id = id;                                           // 0x00118590
    node->handle = (id & 0x000FFFFFu) | (bucket << 20);

    node->field_34 = field_34;                               // 0x001185A0
    node->field_36 = field_36;                               // 0x001185A4
    node->field_38 = field_38;                               // 0x001185B0
    node->field_3c = field_3c;
    node->field_40 = field_40;
    node->field_48 = field_48;                               // 0x001185A8

    node->command_list = AsdGxCommandList_Create();          // 0x001185B8
    node->field_6c = 1;                                      // 0x001185BC
    node->field_74 = 1;                                      // 0x001185C0
    node->field_7c = 1;                                      // 0x001185C4
    node->field_84 = 1;                                      // 0x001185C8
    node->flags |= 0x00190000u;                              // 0x001185D0

    u8* list = reinterpret_cast<u8*>(g_AsdProcessPool.buckets) + bucket * 8u;

    switch (node->state) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            AsdProcessNode* head = *reinterpret_cast<AsdProcessNode**>(list);
            if (head == nullptr) {
                *reinterpret_cast<AsdProcessNode**>(list) = node;        // 0x00118664
                *reinterpret_cast<AsdProcessNode**>(list + 4) = node;    // 0x00118668
                node->prev = nullptr;                                    // 0x0011866C
            } else {
                AsdProcessNode* tail = *reinterpret_cast<AsdProcessNode**>(list + 4);
                tail->next = node;                                       // 0x0011861C
                node->prev = tail;                                       // 0x00118624
                *reinterpret_cast<AsdProcessNode**>(list + 4) = node;    // 0x00118628
            }
            node->next = nullptr;                                        // 0x0011862C
            ++g_AsdProcessPool.process_count;                            // 0x00118638
            break;
        }
        default:
            break;
    }

    if (parent != 0) {
        AsdProc_Attach(
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(parent)),
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(node->handle))); // 0x0011864C
    }
    return node->handle;                                     // 0x00118650
}

// DECOMP_FUNC(0x002c59b8, 180)


// ===========================================================================
// AsdSequence.cpp
// ===========================================================================

// ---------------------------------------------------------------------------
// 0x002C59B8 -- stage a sequence buffer and re-enter the current callback.
//
// The table entry is `table + index*12` (0x002C59C8-0x002C59D0); the selector
// word at +0 must be non-zero.  When `data` is null the staging pair is
// cleared (0x002C5A28-0x002C5A30), otherwise `size` bytes are allocated and
// copied (0x002C5A0C-0x002C5A20).  The callback of the *current* entry is
// tail-called through `bx r0` (0x002C5A50-0x002C5A5C).
// ---------------------------------------------------------------------------

//
void AsdSequence_func_002c59b8(u32 index, const void* data, u32 size) {
    u8* seq = reinterpret_cast<u8*>(0x004e3f4cu);
    u8* entries = *reinterpret_cast<u8**>(seq + 0x00);
    if (*reinterpret_cast<u32*>(entries + index * 12u) == 0u) {
        return;
    }
    *reinterpret_cast<u32*>(seq + 0x0C) = index;
    if (data != nullptr) {
        void* buf = reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c4b84u)(0x100u, 0x100u, 0u, size, 1u);
        *reinterpret_cast<void**>(seq + 0x10) = buf;
        *reinterpret_cast<u32*>(seq + 0x14) = size;
        reinterpret_cast<void (*)(void*, const void*, u32)>(0x002c5ff4u)(buf, data, size);
    } else {
        *reinterpret_cast<u32*>(seq + 0x10) = 0u;
        *reinterpret_cast<u32*>(seq + 0x14) = 0u;
    }
    s32 current = *reinterpret_cast<s32*>(seq + 0x08);
    if (current >= 0) {
        entries = *reinterpret_cast<u8**>(seq + 0x00);
        auto cb = *reinterpret_cast<void (**)()>(entries + static_cast<u32>(current) * 12u + 4u);
        cb();
    }
}

// ===========================================================================
// Task.c
// ===========================================================================

// ---------------------------------------------------------------------------
// 0x002861F8 -- allocate and priority-insert one task.
//
// Arguments: arg0..arg2 in r0..r2, arg3 in r3 (re-read as a float at
// `vldr s0,[sp,#0x20]`, the saved r3 slot), then caller stack words
// [sp+0]=arg4, [sp+4]=payload size (r6), [sp+8]=type (r5),
// [sp+0xC]=priority (r7), [sp+0x10]=payload-init flag (r8)
// (0x00286214-0x00286228).  Allocation is `payload_size + 0x34`
// (0x00286228/0x00286250).
// The list heads live at `0x004C5830 + type*0x10` (0x00286230).
// Insert order is ascending priority and stable for equal priorities:
// before head when head->priority > new (0x002862CC), after tail when
// tail->priority <= new (0x0028630C), otherwise before the first node with a
// larger priority (0x00286350).
// ---------------------------------------------------------------------------

// Readable semantic draft of task allocation and priority-list insertion.
// Keep its field-level explanation beside the exact ARM wrapper; it captures
// the stable equal-priority ordering and payload initialization behavior.
#if 0
void* Task_func_002861f8(void* arg0, void* arg1, void* arg2, f32 arg3,
                         f32 arg4, u32 payload_size, u32 type, u16 priority,
                         u32 init_payload) {
    u32 block_size = payload_size + 0x34u;                    // 0x00286224
    u8* block = static_cast<u8*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, block_size, 1));   // 0x00286254
    if (block == nullptr) {
        return nullptr;                                       // 0x0028625C
    }

    AsdTaskNode* node = reinterpret_cast<AsdTaskNode*>(block);
    node->type = static_cast<u8>(type);                       // 0x00286260
    node->priority = priority;                                // 0x00286268
    node->field_02 = 0;                                       // 0x00286274
    node->field_04 = 0;                                       // 0x00286270
    node->arg0 = arg0;                                        // 0x00286278
    node->arg1 = arg1;
    node->arg2 = arg2;
    node->arg3 = arg3;                                        // 0x00286280
    node->arg4 = arg4;                                        // 0x00286284
    node->field_24 = 0;                                       // 0x00286298
    node->field_28 = 0;
    node->field_2c = 0;
    node->field_30 = 0;
    node->prev = nullptr;                                     // 0x00286290
    node->next = nullptr;                                     // 0x00286294

    AsdTaskList* list = &g_AsdTaskLists[type];                // 0x00286230
    // 0x00286230 performs no range check on `type`; the array at 0x004C5830
    // holds five heads (see the definition in this file).
    AsdTaskNode* head = list->head;
    AsdTaskNode* tail = list->tail;
    const u32 count = list->count;

    if (count == 0) {                                         // 0x002862AC
        list->head = node;                                    // 0x002862B4
        list->tail = node;
    } else if (head->priority > node->priority) {             // 0x002862C4
        AsdTaskNode* previous = head->prev;                   // 0x002862CC
        node->prev = previous;                                // 0x002862D8
        node->next = head;
        if (previous != nullptr) {
            previous->next = node;                            // 0x002862E0
        }
        head->prev = node;                                    // 0x002862EC
        list->head = node;                                    // 0x002862F0
    } else if (tail != nullptr && tail->priority <= node->priority) {
        // 0x0028630C-0x00286330: append after the tail, repair head->prev.
        node->prev = tail;
        node->next = tail->next;
        tail->next = node;
        if (node->next != nullptr) {
            node->next->prev = node;
        }
        list->tail = node;
    } else {
        // 0x00286338-0x00286380: walk from the head to the first larger
        // priority and link the task in front of it.
        AsdTaskNode* current = list->head;
        while (current != nullptr && current->priority <= node->priority) {
            current = current->next;
        }
        if (current != nullptr) {
            AsdTaskNode* previous = current->prev;            // 0x00286350
            node->prev = previous;
            node->next = current;
            if (previous != nullptr) {
                previous->next = node;                        // 0x00286364
            }
            current->prev = node;                             // 0x00286370
        }
    }

    ++list->count;                                            // 0x00286390

    u8* payload = block + 0x34;                               // 0x00286394
    if (init_payload != 0) {
        AsdWork_Zero(payload, payload_size);                  // 0x002863A4
    }
    return payload;                                           // 0x002863A8
}
#endif

// DECOMP_FUNC(0x002861f8, 508)
// Verified standalone boundary: next ledger entry begins at 0x002863F4, after
// this function's list-head, size, and original source-path literals.
extern "C" u32 __h18_lift_002861f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("Task_func_002861f8");
extern "C" u32 __h18_lift_002861f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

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
    r9 = r0;
    r10 = r1;
    r1 = 0x15au;
    r11 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = (sp) + (0x50u);
    r6 = _cfg_rd32((sp + 0x4cu));
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    s[16] = _cfg_rd32((sp + 0x48u));
    r0 = (r6) + (0x34u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x4c5830u;
    r4 = (r0) + ((r5 << 4u));
    r0 = (0x28623cu) + (0x188u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002863ac; }
    _cfg_wr8((r0 + 0x3u), r5);
    r1 = 0x0u;
    _cfg_wr16(r0, r7);
    r2 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr8((r0 + 0x2u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    _cfg_wr32(_b + 8u, r11);
    }
    s[0] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[16]);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = r0; }
    if (Z) { { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } }
    if (Z) { goto L_00286384; }
    r3 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C || Z) { goto L_002862f8; }
    r2 = _cfg_rd32((r12 + 0x1cu));
    r3 = (r0) + (0x1cu);
    r1 = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0x20u), r1); }
    r2 = _cfg_rd32((r1 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0x1cu), r1); }
    _cfg_wr32(r4, r0);
    goto L_00286384;
L_002862f8:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286338; }
    r1 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C && !Z) { goto L_00286338; }
    _cfg_wr32((r0 + 0x1cu), r2);
    r2 = _cfg_rd32((r2 + 0x20u));
    r1 = r0;
    _cfg_wr32((r0 + 0x20u), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r2 + 0x20u), r0);
    r2 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0x1cu), r1); }
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_00286384;
L_00286338:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286384; }
L_00286344:;
    r2 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C || Z) { goto L_00286378; }
    r3 = _cfg_rd32((r1 + 0x1cu));
    r2 = r0;
    _cfg_wr32((r0 + 0x1cu), r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x20u), r1);
    if (!Z) { _cfg_wr32((r3 + 0x20u), r2); }
    r1 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x1cu), r2); }
    goto L_00286384;
L_00286378:;
    r1 = _cfg_rd32((r1 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00286344; }
L_00286384:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r1);
    r4 = (r0) + (0x34u);
    if (Z) { goto L_002863a8; }
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
L_002863a8:;
    r0 = r4;
L_002863ac:;
    sp = (sp) + (0xcu);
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

} // namespace smt4::engine
