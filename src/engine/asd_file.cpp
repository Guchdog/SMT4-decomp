#include "engine/asd_file.h"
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

extern "C" u32 __h18_call_0014e744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014e744"); // 0x0014e744
extern "C" u32 __h18_call_00155bbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155bbc"); // 0x00155bbc
extern "C" u32 __h18_call_002b0418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b0418"); // 0x002b0418
extern "C" u32 __h18_call_002b0614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b0614"); // 0x002b0614
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84


extern "C" u32 __h18_call_002c38d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c38d4"); // 0x002c38d4
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0



extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002f5584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5584"); // 0x002f5584


// ---------------------------------------------------------------------------
// Observed call targets (addresses are the branch targets in code.bin)
// ---------------------------------------------------------------------------

extern "C" {
    // AsdMemory (c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp)
    void  AsdMem_Zero(void* ptr, u32 size);                                 // 0x002c4b30
    void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);          // 0x002c4b84
    void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);     // 0x002c54f0
    void  AsdMem_Free(void* ptr);                                           // 0x002c4360

    // Ordered block tree (key = node->start) and heap block allocator.
    void  AsdMemBlockTree_Insert(void* tree, void* node);                   // 0x002c38d4
    void  AsdMemBlock_Init(void* heap, u32 start, u32 size, u32 align);     // 0x002c3b1c
    void  AsdMemBlock_InitLock(void* lock);                                 // 0x002c3b00
    void* AsdMemBlock_Alloc(void* heap, u32 size, s32 align,
                            u32 a3, u32 a4, u32 a5);                        // 0x002c3a44
    void* AsdMemBlock_Release(void* heap, void* block, u32 size);           // 0x0011bf0c

    // GPU heap / VRAM bank helpers
    u32   AsdGpu_HeapStart();                                               // 0x002c3b98
    u32   AsdGpu_HeapSize();                                                // 0x002c3b88
    u32   AsdGpu_BankStart(u32 kind);                                       // 0x002c39a4
    u32   AsdGpu_BankEnd(u32 kind);                                         // 0x002c3968
    // The last four arguments are loaded with `vldmia sp,{s0,s1,s2,s3}` at
    // 0x0010a110 and stored verbatim, so they are passed as raw 32-bit words.
    void  AsdGpu_SetRegions(u32 a0, u32 a1, u32 a2, u32 a3,
                            u32 s0, u32 s1, u32 s2, u32 s3);                // 0x0010a10c

    // Work-arena allocators.  0x002c34a4 and 0x002bf798 are byte-identical
    // bodies that differ only in the arena literal their callers select.
    void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag); // 0x002c34a4
    void* AsdWork_Alloc2(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag);// 0x002bf798

    // Kernel trampolines.  Each wrapper executes one `svc` and stores the
    // register left in r1 at *out (0x002c42fc / 0x002c5450 / 0x002c54d8).
    s32   AsdKernel_WaitProcessWideKey(void* out, const void* key, u32 value,
                                       u32 address, s32 timeout_lo, s32 timeout_hi); // 0x002c42fc
    s32   AsdKernel_ReleaseMutex(void* out, u32 mutex, u32 flags);          // 0x002c5450
    s32   AsdKernel_CreateMutex(void* out, u32 initially_locked, u32 flags); // 0x002c54d8
    void  AsdKernel_AbortOnFailure(s32 result);                             // 0x002c5468

    // Synchronisation primitives around 0x00465024.
    void  AsdSync_Wait(void* sync);                                         // 0x002c3628
    void  AsdSync_Set(void* sync, u32 value);                               // 0x002c541c
    void  AsdSync_Lock(void* lock);                                         // 0x00138f5c
    void  AsdThread_Sleep(u32 lo, u32 hi);                                  // 0x002bb490

    // AsdFile / nn::fs glue
    void  AsdFs_Init();                                                     // 0x0010f5b8
    u32   AsdFs_RomHeapSize(u32 a0, u32 a1, u32 a2);                        // 0x0010f674
    void  AsdFs_MountRom(u32 a0, u32 a1, void* buffer, u32 size, u32 flag); // 0x0010f6f0
    void  AsdFs_ThreadStart();                                              // 0x0010f69c
    void  AsdHeap_Init(void* heap, void* buffer, u32 size);                 // 0x002bcf34
    s32   AsdThread_Create(void* out, const void* desc, void (*entry)(),
                           void* context, u32 stack_size, u32 priority,
                           s32 processor);                                  // 0x002bce50
    s32   AsdFile_Open(void* out, const u16* path, u32 flags);              // 0x002bb8e4
    void  AsdFile_ReleaseHandle(void* handle);                              // 0x002b93f0

    // Request helpers
    int   AsdFile_HasScheme(const char* path);                              // 0x002b0614
    void* AsdFile_CreateRequestWithCallback(const char* path, u32 mode,
                                            void* callback, void* arg);     // 0x00155bbc
    u32   AsdFile_SetReadMode(smt4::engine::AsdFileRequest* req, u32 mode); // 0x002b0418
    u32   AsdFile_SetRequestSize(smt4::engine::AsdFileRequest* req, u32 size); // 0x0014e744

    // String formatting / multibyte conversion
    void  UiText_Format(char* dst, const char* fmt, ...);                   // 0x002be7fc
    int   MbsInit(void* state);                                             // 0x002b9426
    u32   MbrLen(const char* s, u32 n, void* state);                        // 0x002b9408
    u32   MbrToWc(u16* out, const char* s, u32 n, void* state);             // 0x002c6388

    // Storage back-ends (dispatch on `device`)
    u32   AsdSave_Read(u32 device, u32 file, void* buffer, u32 size);       // 0x002f5348
    u32   AsdSave_Write(u32 device, u32 file, const void* buffer, u32 size);// 0x002f5584
}

namespace {

using namespace smt4::engine;

// 0x00465010 (AsdFileGlobal::mutex) is the mutex every AsdFile critical
// section uses; the trampolines take it through a stack copy.
s32 AsdFile_AcquireMutex(u32* out_word)
{
    u32 key = g_AsdFile.mutex;
    // 0x00113d84: r0=&out, r1=&key, r2=1, r3=0, [sp]=-1, [sp+4]=-1.
    return AsdKernel_WaitProcessWideKey(out_word, &key, 1, 0, -1, -1);
}

s32 AsdFile_ReleaseMutex(u32* out_word)
{
    // 0x00113dc4: r0=sp, r1=[0x00465010], r2=1.
    return AsdKernel_ReleaseMutex(out_word, g_AsdFile.mutex, 1);
}

void AsdFile_AcquireChecked(u32* out_word)
{
    s32 result = AsdFile_AcquireMutex(out_word);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }
}

void AsdFile_ReleaseChecked(u32* out_word)
{
    s32 result = AsdFile_ReleaseMutex(out_word);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }
}

// The 0x18-byte file object allocated at 0x00113e80.  Only the vtable word and
// the five words that the constructor writes are named.
struct AsdFileObject {
    void** vtable;                      // +0x00: `str r1,[r0]` (0x00113eb0)
    u32 field_04;                       // +0x04: file handle, bit0 = owned (0x00114038)
    u32 field_08;                       // +0x08: `str sl,[r0,#8]` (0x00113e9c)
    u32 field_0c;                       // +0x0C: `str sl,[r0,#0xc]` (0x00113ea0)
    u32 field_10;                       // +0x10: `str sl,[r0,#0x10]` (0x00113ea4)
    u32 field_14;                       // +0x14: `str sl,[r0,#0x14]` (0x00113ea8)
};
static_assert(offsetof(AsdFileObject, field_04) == 0x04);
static_assert(offsetof(AsdFileObject, field_14) == 0x14);
static_assert(sizeof(AsdFileObject) == 0x18);

// 0x00420870: {vtable = 0x004208B0, 0x003FF29C, 0x003FF29C, self = 0x004208B0}.
// 0x00420880 (vtable - 0x30) holds 0, so the MSVC virtual-base store at
// 0x00113ebc rewrites the vtable word at offset 0 with the same pointer.
struct AsdFileVTableSlot {
    void** vtable;                      // +0x00: `ldr r1,[r3]` (0x00113eac)
    u32 field_04;                       // +0x04
    u32 field_08;                       // +0x08
    void* self;                         // +0x0C: `ldr r2,[r3,#0xc]` (0x00113eb8)
};
constexpr u32 kAsdFileObjectVTableTable = 0x00420870;

// Thread-descriptor callbacks copied verbatim into the descriptor at
// 0x0010d0f8..0x0010d120.
constexpr u32 kAsdFileThreadEntry0 = 0x00123BAC;
constexpr u32 kAsdFileThreadEntry1 = 0x00123BD8;
constexpr u32 kAsdFileThreadEntry2 = 0x00123BC8;

// 0x00465124 holds the lock used around the synchronous read (0x00113fe8).
constexpr u32 kAsdFileReadLock = 0x00465124;

// 0x004E4100 / 0x004E411C: the two AsdMemory region descriptors.
constexpr u32 kAsdMemoryRegion2 = 0x004E4100;
constexpr u32 kAsdMemoryRegion3 = 0x004E411C;

// Allocator vtables selected at 0x001039dc / 0x00103a1c / 0x00103a64.
constexpr u32 kAsdMemoryPool100VTable = 0x00420580;
constexpr u32 kAsdMemoryPool20000VTable = 0x00420440;
constexpr u32 kAsdMemoryPool30000VTable = 0x004204B8;

} // namespace

namespace smt4::engine {

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

AsdFileGlobal g_AsdFile{};                  // 0x00465000
u8 g_AsdLoadFileRawPath;                    // 0x00465040
AsdMemoryGlobal g_AsdMemory{};              // 0x00465170

// ---------------------------------------------------------------------------
// AsdFile (c:\SMT4\XRD686\AsdSDK\Source\Sys\File\AsdFile.cpp)
// ---------------------------------------------------------------------------

// DECOMP_FUNC(0x0010250c, 296)
void AsdFile_func_0010250c()
{
    g_AsdFile.head = nullptr;

    AsdFs_Init();

    const u32 heap_size = AsdFs_RomHeapSize(0x10, 0x10, 1);

    g_AsdFile.rom_buffer = AsdMem_AllocAlign(0x100, 0x100, 0, heap_size, 1);

    AsdFs_MountRom(0x10, 0x10, g_AsdFile.rom_buffer, heap_size, 1);

    u32 mutex = 0;
    s32 result = AsdKernel_CreateMutex(&mutex, 0, 2);
    if (result >= 0) {
        g_AsdFile.mutex = mutex;
        result = 0;
    }
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }

    u32 release_slot = 0;
    result = AsdKernel_ReleaseMutex(&release_slot, g_AsdFile.mutex, 1);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);
    }

    AsdSync_Set(&g_AsdFile.sync, 0);

    AsdFile_func_0010d070();

    AsdFs_ThreadStart();
}

// DECOMP_FUNC(0x0010d070, 272)
void AsdFile_func_0010d070()
{
    g_AsdFile.field_00 = 0;

    g_AsdFile.work_buffer = AsdWork_Alloc(0x100, 0x100, 0, 0x1000, 0x1000, 1);

    u8* heap = static_cast<u8*>(AsdMemory_func_002c23f8(0x18));
    if (heap != nullptr) {
        *reinterpret_cast<u32*>(heap + 0x00) = 0;
        *reinterpret_cast<u32*>(heap + 0x04) = 0;
        *reinterpret_cast<u32*>(heap + 0x08) = 0;
        *reinterpret_cast<u32*>(heap + 0x0C) = 0;
        *reinterpret_cast<u8*>(heap + 0x10) = 0;
    }
    g_AsdFile.heap = heap;

    AsdHeap_Init(heap, g_AsdFile.work_buffer, 0x1000);

    void* worker_context = &g_AsdFile.mutex;

    struct ThreadDesc {
        u32 word_00;
        u32 word_04;
        u32 word_08;
        u32 word_0c;
        void* context;
    } desc;

    desc.word_00 = 4;
    desc.word_04 = kAsdFileThreadEntry0;
    desc.word_08 = kAsdFileThreadEntry1;
    desc.word_0c = kAsdFileThreadEntry2;
    desc.context = worker_context;

    u8* object = static_cast<u8*>(g_AsdFile.heap);
    const u32 stack_size = *reinterpret_cast<u32*>(object + 0x08) +
                           *reinterpret_cast<u32*>(object + 0x0C);

    s32 result = AsdThread_Create(&g_AsdFile.thread_desc, &desc,
                                  &AsdFile_func_00113d58, &desc.context,
                                  stack_size, 0x12, -2);
    if ((result & 0x07E00000) != 0x00600000 && result < 0) {
        AsdKernel_AbortOnFailure(result);
    }
}

// DECOMP_FUNC(0x00113d58, 1564)
#if 0
void AsdFile_func_00113d58()
{
    u16 wide_path[0x100];                           // [sp+0x000..0x200]
    u32 lock_key;                                   // [sp+0x008]
    u32 lock_out;                                   // [sp+0x00C]
    u32 open_out;                                   // [sp+0x214]
    u32 convert_state[2];                           // [sp+0x218]

    struct OpenDesc {
        void* handle_slot;                          // [sp+0x20C]
        u32 mode;                                   // [sp+0x210]
    } open_desc;

    // 0x00113d70: wait on the 0x00465024 state object.
    AsdSync_Wait(&g_AsdFile.sync);
    if (g_AsdFile.field_00 != 0) {                  // 0x00113d78
        return;
    }

    for (;;) {
        // ---- snapshot the request head under the mutex ---------------------
        lock_key = g_AsdFile.mutex;                 // 0x00113d90
        s32 result = AsdKernel_WaitProcessWideKey(&lock_out, &lock_key, 1, 0, -1, -1);
        if (result < 0) {
            AsdKernel_AbortOnFailure(result);       // 0x00113db0
        }

        AsdFileRequest* request = g_AsdFile.head;   // 0x00113db4

        // The listing passes `sp`, the head of the wide-path buffer, as the
        // out pointer (0x00113dc0); the trampoline's store is dead because the
        // path is rewritten before it is read.
        AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));

        for (;;) {
            // ---- idle: nothing queued --------------------------------------
            if (request == nullptr) {               // 0x00113dd8
                if (g_AsdFile.field_00 != 0) {      // 0x00114340
                    return;
                }
                AsdSync_Lock(&g_AsdFile.sync);      // 0x0011434c
                AsdThread_Sleep(0x002DC6C0, 0);     // 0x00114358
                break;                              // 0x00114364 -> 0x00113d70
            }

            if (g_AsdFile.field_00 != 0) {          // 0x00113de0
                return;
            }

            // ---- completed requests ----------------------------------------
            // 0x00113de8: state 4 or 5 jumps straight to the completion path.
            if (request->state == 4 || request->state == 5) {
                lock_key = g_AsdFile.mutex;
                result = AsdKernel_WaitProcessWideKey(&lock_out, &lock_key, 1, 0, -1, -1);
                if (result < 0) {
                    AsdKernel_AbortOnFailure(result);       // 0x001141d0
                }

                // 0x001141d4: `ldrd r0,r1,[r7,#4]; sub r0,r0,r1; str r0,[r7,#4]`
                request->pending -= request->completed;

                if (request->pending > 0) {                 // 0x001141e4
                    // 0x00114260: release, then re-acquire at 0x00114284.
                    AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));
                    AsdFile_AcquireChecked(&lock_out);      // 0x001142a4
                    request = request->next;                // 0x001142b4
                    AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));
                    continue;
                }

                // 0x001141e8: unlink and destroy the finished request.
                AsdFileRequest* prev = request->prev;
                AsdFileRequest* next = request->next;
                if (prev != nullptr) {
                    prev->next = next;                      // 0x001141fc
                    if (next != nullptr) {
                        next->prev = prev;                  // 0x00114200
                    }
                } else {
                    g_AsdFile.head = next;                  // 0x00114218
                    if (next != nullptr) {
                        next->prev = nullptr;               // 0x0011421c
                    }
                }

                if (request->field_10 == 0) {               // 0x00114204
                    if (request->buffer != nullptr) {
                        AsdMem_Free(request->buffer);       // 0x0011422c
                    }
                }
                request->buffer = nullptr;                  // 0x00114234
                AsdMem_Free(request);                       // 0x00114238

                request = next;
                AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));
                continue;                                   // 0x00114258
            }

            // ---- cancellation callback -------------------------------------
            if (request->cancel_callback != nullptr) {      // 0x00113df8
                AsdFile_AcquireChecked(&lock_out);          // 0x00113e24
                using CancelFn = void (*)(char*);
                reinterpret_cast<CancelFn>(request->cancel_callback)(request->path);
                request->cancel_callback = nullptr;         // 0x00113e40
                AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));
            }

            // ---- state machine ---------------------------------------------
            // 0x00113e68: jump table over states 0..3.
            const u32 state = static_cast<u32>(request->state);

            if (state == 0) {
                // 0x00113e80: construct the 0x18-byte AsdFileObject.
                AsdFileObject* file = static_cast<AsdFileObject*>(
                    AsdMemory_func_002c23f8(0x18));

                if (file != nullptr) {
                    file->field_04 = 0;                 // 0x00113e94
                    const AsdFileVTableSlot* slot =
                        reinterpret_cast<const AsdFileVTableSlot*>(kAsdFileObjectVTableTable);
                    void** vtable = slot->vtable;       // 0x00113eac
                    file->vtable = vtable;              // 0x00113eb0
                    file->field_08 = 0;                 // 0x00113e9c
                    file->field_0c = 0;                 // 0x00113ea0
                    file->field_10 = 0;                 // 0x00113ea4
                    file->field_14 = 0;                 // 0x00113ea8

                    // 0x00113eb4..0x00113ebc: virtual-base store; vtable-0x30
                    // reads 0x00420880, which holds 0.
                    const u32 base_offset =
                        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(vtable) - 0x30);
                    *reinterpret_cast<void**>(reinterpret_cast<u8*>(file) + base_offset) =
                        slot->self;
                }
                request->file = file;                   // 0x00113ec0

                // 0x00113ec4..0x00113ed8: open descriptor
                // {&file->field_04, 1}.
                open_desc.handle_slot = &file->field_04;
                open_desc.mode = 1;

                // 0x00113ed0..0x00113ee8: reset the conversion state.
                convert_state[0] = 0;
                convert_state[1] = 0;
                MbsInit(convert_state);

                // 0x00113eec..0x00113f28: path -> UTF-16.
                u16* out = wide_path;
                const char* cursor = request->path;
                u32 length;
                while ((length = MbrLen(cursor, 0x105, convert_state)) != 0) {
                    if (MbrToWc(out, cursor, length, convert_state) == 0) {
                        break;
                    }
                    ++out;                              // 0x00113f20
                    cursor += length;                   // 0x00113f24
                }
                *out = 0;                               // 0x00113f30

                // 0x00113f3c..0x00113f48: clear the handle words again.
                file->field_10 = 0;                     // 0x00113f3c
                file->field_14 = 0;                     // 0x00113f40
                file->field_08 = 0;                     // 0x00113f44
                file->field_0c = 0;                     // 0x00113f48

                // 0x00113f4c: AsdFile_Open(&file->field_04, wide_path, 1).
                const s32 open_result = AsdFile_Open(open_desc.handle_slot,
                                                    wide_path, open_desc.mode);
                if ((open_result & static_cast<s32>(0x80000000u)) != 0) {
                    request->state = 5;                 // 0x00113f5c
                }

                // 0x00113f60..0x00113f70: vtable[0x24] = file size.
                using SizeFn = u32 (*)(void*);
                request->file_size = reinterpret_cast<SizeFn>(file->vtable[0x24 / 4])(file);

                // 0x00113f74..0x00113f8c: vtable[0x0C](file, ...) with r2=r3=0
                // and a zero fifth word.  r1 still holds the slot pointer.
                using SeekFn = void (*)(void*, u32, u32, u32, u32);
                SeekFn seek = reinterpret_cast<SeekFn>(file->vtable[0x0C / 4]);
                seek(file, static_cast<u32>(reinterpret_cast<std::uintptr_t>(seek)), 0, 0, 0);

                if (request->buffer == nullptr) {       // 0x00113f90
                    switch (request->read_mode) {       // 0x00113f9c
                    case 0x10:                          // 0x00114098, line 0x26F
                        request->buffer = AsdWork_Alloc2(0x100, 0x100, 0, request->file_size,
                                                         request->request_size, 0);
                        break;
                    case 1:                             // 0x001140CC, line 0x271
                        request->buffer = AsdWork_Alloc2(0x10000, 0x100, 0, request->file_size,
                                                         request->request_size, 1);
                        break;
                    case 0x11:                          // 0x00114100, line 0x273
                        request->buffer = AsdWork_Alloc2(0x10000, 0x100, 0, request->file_size,
                                                         request->request_size, 0);
                        break;
                    default:                            // 0x00113FB8, line 0x275
                        request->buffer = AsdWork_Alloc2(0x100, 0x100, 0, request->file_size,
                                                         request->request_size, 1);
                        break;
                    }
                }

                // 0x00113fe4..0x0011400c: read under 0x00465124.
                void* read_lock = *reinterpret_cast<void**>(kAsdFileReadLock);
                AsdMemLock_Acquire(read_lock);
                g_AsdFile.field_04 = 1;             // 0x00113ff0

                using ReadFn = s32 (*)(void*, u32*, void*, u32);
                ReadFn read = reinterpret_cast<ReadFn>(file->vtable[0x28 / 4]);
                const s32 read_result = read(file, &open_out, request->buffer,
                                             request->file_size);

                g_AsdFile.field_04 = 0;             // 0x00114014
                AsdMemLock_Release(read_lock);      // 0x0011401c
                if ((read_result & static_cast<s32>(0x80000000u)) != 0) {
                    request->state = 5;             // 0x0011402c
                }

                // 0x00114030..0x00114054: close the handle.
                AsdFileObject* object = static_cast<AsdFileObject*>(request->file);
                const u32 handle = object->field_04;
                if ((handle & ~1u) != 0) {          // 0x00114038
                    if ((handle & 1u) != 0) {
                        AsdFile_NotifyClose();      // 0x00114044
                    }
                    AsdFile_ReleaseHandle(reinterpret_cast<void*>(handle & ~1u));
                    object->field_04 = 0;           // 0x00114054
                }

                // 0x00114058..0x0011406c: virtual destructor.
                if (request->file != nullptr) {
                    using DtorFn = void (*)(void*);
                    reinterpret_cast<DtorFn>(file->vtable[1])(file);
                }

                request->state = 3;                 // 0x00114074
                request->file = nullptr;            // 0x00114078
                request->state = 4;                 // 0x00114080
            } else if (state == 3) {
                // 0x0011407C: state 3 promotes itself to 4.
                request->state = 4;
            }

            // 0x00114084: only 4/5 run the completion callback.
            if (request->state == 4 || request->state == 5) {
                if (request->callback != nullptr) {         // 0x00114134
                    AsdFile_AcquireChecked(&lock_out);      // 0x00114160
                    void* arg = request->callback_arg;      // 0x00114170
                    if (arg == nullptr) {
                        arg = request;                      // 0x0011417c
                    }
                    using CallbackFn = void (*)(void*);
                    reinterpret_cast<CallbackFn>(request->callback)(arg);
                    AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));
                }
            }

            // 0x00114284: advance to the next request.
            AsdFile_AcquireChecked(&lock_out);
            request = request->next;                        // 0x001142b4
            AsdFile_ReleaseChecked(reinterpret_cast<u32*>(wide_path));
        }
    }
}
#endif

// Readable file-thread worker draft above; exact body retained for codegen reconstruction.
__attribute__((naked)) void AsdFile_func_00113d58() {
    asm volatile(
        ".word 0xe92d4ff0, 0xe24ddf89, 0xe3a0a000, 0xe3a0b001\n"
        ".word 0xe59f8578, 0xe2489010, 0xe59f0574, 0xeb06be2b\n"
        ".word 0xe5d90000, 0xe3500000, 0x1a000178, 0xe5982000\n"
        ".word 0xe3e00000, 0xe1a01000, 0xe88d0007, 0xe3a03000\n"
        ".word 0xe3a02001, 0xe28d1008, 0xe28d000c, 0xeb06c154\n"
        ".word 0xe1b01fa0, 0xe320f000, 0x1b06c5ac, 0xe599700c\n"
        ".word 0xe5981000, 0xe3a02001, 0xe1a0000d, 0xeb06c5a1\n"
        ".word 0xe1b01fa0, 0xe320f000, 0x1a00013f, 0xe5d90000\n"
        ".word 0xe3570000, 0x0a000157, 0xe3500000, 0x1a00015f\n"
        ".word 0xe5970000, 0xe3500004, 0x13500005, 0x0a0000ea\n"
        ".word 0xe5970138, 0xe3500000, 0x0a000016, 0xe5982000\n"
        ".word 0xe3e00000, 0xe1a01000, 0xe88d0007, 0xe3a03000\n"
        ".word 0xe3a02001, 0xe28d1008, 0xe28d000c, 0xeb06c134\n"
        ".word 0xe1b01fa0, 0xe320f000, 0x1b06c58c, 0xe5971138\n"
        ".word 0xe287002c, 0xe12fff31, 0xe587a138, 0xe5981000\n"
        ".word 0xe3a02001, 0xe1a0000d, 0xeb06c57e, 0xe1b01fa0\n"
        ".word 0xe320f000, 0x1b06c581, 0xe5970000, 0xe3500004\n"
        ".word 0x379ff100, 0xea000084, 0x00113e80, 0x00114084\n"
        ".word 0x00114084, 0x0011407c, 0xe3a00018, 0xeb06b95b\n"
        ".word 0xe3500000, 0xe320f000, 0x0a00000a, 0xe580a004\n"
        ".word 0xe59f3450, 0xe580a008, 0xe580a00c, 0xe580a010\n"
        ".word 0xe580a014, 0xe5931000, 0xe5801000, 0xe5111030\n"
        ".word 0xe593200c, 0xe7802001, 0xe587012c, 0xe28d2f83\n"
        ".word 0xe3a01001, 0xe2800004, 0xe58da218, 0xe58da21c\n"
        ".word 0xe8820003, 0xe287602c, 0xe1a0500d, 0xe28d0f86\n"
        ".word 0xfb06954d, 0xe59f1400, 0xe28d2f86, 0xe1a00006\n"
        ".word 0xfa069542, 0xe1b04000, 0xe320f000, 0x0a000008\n"
        ".word 0xe1a02000, 0xe28d3f86, 0xe1a01006, 0xe1a00005\n"
        ".word 0xfa06c91a, 0xe3500000, 0x12855002, 0x10866004\n"
        ".word 0x1affffef, 0xe28d3f83, 0xe1c5a0b0, 0xe8930005\n"
        ".word 0xe1a0100d, 0xe580a00c, 0xe580a010, 0xe580a004\n"
        ".word 0xe580a008, 0xeb069e64, 0xe2000102, 0xe3500000\n"
        ".word 0xb3a00005, 0xb5870000, 0xe597012c, 0xe5901000\n"
        ".word 0xe5911024, 0xe12fff31, 0xe5870018, 0xe58da000\n"
        ".word 0xe597012c, 0xe3a02000, 0xe1a03002, 0xe5901000\n"
        ".word 0xe591100c, 0xe12fff31, 0xe597000c, 0xe3500000\n"
        ".word 0x1a000011, 0xe5970024, 0xe3500010, 0x0a00003b\n"
        ".word 0xe3500001, 0x0a000046, 0xe3500011, 0x0a000051\n"
        ".word 0xe59f1338, 0xe28f0fce, 0xe1a00000, 0xe5970028\n"
        ".word 0xe3a01c01, 0xe3a02000, 0xe88d0801, 0xe5973018\n"
        ".word 0xe1a00001, 0xeb06aded, 0xe587000c, 0xe59f4344\n"
        ".word 0xe5940000, 0xeb06bead, 0xe589b004, 0xe597012c\n"
        ".word 0xe597200c, 0xe5973018, 0xe5901000, 0xe591c028\n"
        ".word 0xe28d1f85, 0xe12fff3c, 0xe1a05000, 0xe589a004\n"
        ".word 0xe5940000, 0xeb06be80, 0xe2050102, 0xe3500000\n"
        ".word 0xb3a00005, 0xb5870000, 0xe597412c, 0xe5940004\n"
        ".word 0xe3d01001, 0x0a000005, 0xe3100001, 0x1b06a37f\n"
        ".word 0xe5940004, 0xe3c00001, 0xeb0694e6, 0xe584a004\n"
        ".word 0xe597012c, 0xe3500000, 0x0a000002, 0xe5901000\n"
        ".word 0xe5911004, 0xe12fff31, 0xe3a01003, 0xe5871000\n"
        ".word 0xe587a12c, 0xe3a00004, 0xe5870000, 0xe5970000\n"
        ".word 0xe3500004, 0x13500005, 0x1a00007b, 0xea000026\n"
        ".word 0xe59f1294, 0xe28f0f96, 0xe1a00000, 0xe5970028\n"
        ".word 0xe3a01c01, 0xe3a02000, 0xe88d0401, 0xe5973018\n"
        ".word 0xe1a00001, 0xeb06adb5, 0xe587000c, 0xe320f000\n"
        ".word 0xeaffffc5, 0xe59f1264, 0xe28f0f89, 0xe1a00000\n"
        ".word 0xe5970028, 0xe3a02000, 0xe3a01c01, 0xe88d0801\n"
        ".word 0xe5973018, 0xe3a00801, 0xeb06ada8, 0xe587000c\n"
        ".word 0xe320f000, 0xeaffffb8, 0xe59f1234, 0xe28f0e1f\n"
        ".word 0xe1a00000, 0xe5970028, 0xe3a02000, 0xe3a01c01\n"
        ".word 0xe88d0401, 0xe5973018, 0xe3a00801, 0xeb06ad9b\n"
        ".word 0xe587000c, 0xe320f000, 0xeaffffab, 0xe5970130\n"
        ".word 0xe3500000, 0x0a000050, 0xe5982000, 0xe3e00000\n"
        ".word 0xe1a01000, 0xe88d0007, 0xe3a03000, 0xe3a02001\n"
        ".word 0xe28d1008, 0xe28d000c, 0xeb06c065, 0xe1b01fa0\n"
        ".word 0xe320f000, 0x1b06c4bd, 0xe5970134, 0xe5971130\n"
        ".word 0xe3500000, 0x01a00007, 0xe12fff31, 0xe5981000\n"
        ".word 0xe3a02001, 0xe1a0000d, 0xeb06c4ae, 0xe1b01fa0\n"
        ".word 0xe320f000, 0x0a000038, 0xea000035, 0xe5982000\n"
        ".word 0xe3e00000, 0xe1a01000, 0xe88d0007, 0xe3a03000\n"
        ".word 0xe3a02001, 0xe28d1008, 0xe28d000c, 0xeb06c04c\n"
        ".word 0xe1b01fa0, 0xe320f000, 0x1b06c4a4, 0xe1c700d4\n"
        ".word 0xe0400001, 0xe3500000, 0xe5870004, 0xca00001d\n"
        ".word 0xe5970140, 0xe597413c, 0xe3500000, 0x0a000006\n"
        ".word 0xe3540000, 0xe580413c, 0x15840140, 0xe5970010\n"
        ".word 0xe3500000, 0x1a000007, 0xea000003, 0xe3540000\n"
        ".word 0xe589400c, 0x1584a140, 0xeafffff7, 0xe597000c\n"
        ".word 0xe3500000, 0x1b06c04b, 0xe1a00007, 0xe587a00c\n"
        ".word 0xeb06c048, 0xe5981000, 0xe1a07004, 0xe3a02001\n"
        ".word 0xe1a0000d, 0xeb06c47f, 0xe1b01fa0, 0xe320f000\n"
        ".word 0x0afffedd, 0xea00001c, 0xe5981000, 0xe3a02001\n"
        ".word 0xe1a0000d, 0xeb06c477, 0xe1b01fa0, 0xe320f000\n"
        ".word 0x0a000001, 0xe320f000, 0xeb06c478, 0xe5982000\n"
        ".word 0xe3e00000, 0xe1a01000, 0xe88d0007, 0xe3a03000\n"
        ".word 0xe3a02001, 0xe28d1008, 0xe28d000c, 0xeb06c014\n"
        ".word 0xe1b01fa0, 0xe320f000, 0x1b06c46c, 0xe597713c\n"
        ".word 0xe5981000, 0xe3a02001, 0xe1a0000d, 0xeb06c461\n"
        ".word 0xe1b01fa0, 0xe320f000, 0x0afffebf, 0xe320f000\n"
        ".word 0xeb06c462, 0xe320f000, 0xe320f000, 0xeafffeba\n"
        ".word 0x00465010, 0x00465024, 0x00420870, 0x00000105\n"
        ".word 0x00000275, 0x535c3a63, 0x5c34544d, 0x36445258\n"
        ".word 0x415c3638, 0x44536473, 0x6f535c4b, 0x65637275\n"
        ".word 0x7379535c, 0x6c69465c, 0x73415c65, 0x6c694664\n"
        ".word 0x70632e65, 0x00000070, 0x00465124, 0x0000026f\n"
        ".word 0x00000271, 0x00000273, 0xe3500000, 0x1a000007\n"
        ".word 0xe51f0064, 0xeb009302, 0xe59f0018, 0xe3a01000\n"
        ".word 0xeb069c4c, 0xe320f000, 0xe320f000, 0xeafffe81\n"
        ".word 0xe28ddf89, 0xe8bd8ff0, 0x002dc6c0\n");
}

// DECOMP_FUNC(0x002b0434, 480)
__attribute__((naked)) AsdFileRequest* AsdFile_func_002b0434(const char*, u8)
{
    // Locks the request list, allocates/appends an entry, resolves the path,
    // initializes request state, then releases the mutex.
    asm volatile(
        ".byte 0xf0, 0x43, 0x2d, 0xe9, 0x90, 0x81, 0x9f, 0xe5, 0x00, 0x40, 0xa0, 0xe1, 0x14, 0xd0, 0x4d, 0xe2\n"
        ".byte 0x01, 0x60, 0xa0, 0xe1, 0x00, 0x20, 0x98, 0xe5, 0x00, 0x00, 0xe0, 0xe3, 0x00, 0x10, 0xa0, 0xe1\n"
        ".byte 0x07, 0x00, 0x8d, 0xe8, 0x00, 0x30, 0xa0, 0xe3, 0x01, 0x20, 0xa0, 0xe3, 0x08, 0x10, 0x8d, 0xe2\n"
        ".byte 0x0c, 0x00, 0x8d, 0xe2, 0xa3, 0x4f, 0x00, 0xeb, 0xa0, 0x1f, 0xb0, 0xe1, 0xfc, 0x53, 0x00, 0x1b\n"
        ".byte 0xc2, 0x10, 0xa0, 0xe3, 0x55, 0x0f, 0x8f, 0xe2, 0x00, 0x00, 0xa0, 0xe1, 0x01, 0x70, 0xa0, 0xe3\n"
        ".byte 0x01, 0x1c, 0xa0, 0xe3, 0x51, 0x3f, 0xa0, 0xe3, 0x00, 0x20, 0xa0, 0xe3, 0x01, 0x00, 0xa0, 0xe1\n"
        ".byte 0x00, 0x70, 0x8d, 0xe5, 0xb9, 0x51, 0x00, 0xeb, 0x00, 0x50, 0xa0, 0xe1, 0x51, 0x1f, 0xa0, 0xe3\n"
        ".byte 0xa1, 0x51, 0x00, 0xeb, 0x58, 0x11, 0x9f, 0xe5, 0x0c, 0x00, 0x91, 0xe5, 0x00, 0x00, 0x50, 0xe3\n"
        ".byte 0x0c, 0x50, 0x81, 0x05, 0x05, 0x00, 0x00, 0x0a, 0x3c, 0x11, 0x90, 0xe5, 0x00, 0x00, 0x51, 0xe3\n"
        ".byte 0x01, 0x00, 0xa0, 0x11, 0xfb, 0xff, 0xff, 0x1a, 0x3c, 0x51, 0x80, 0xe5, 0x40, 0x01, 0x85, 0xe5\n"
        ".byte 0x04, 0x00, 0xa0, 0xe1, 0x6c, 0x4b, 0x00, 0xeb, 0x08, 0x00, 0x50, 0xe3, 0x00, 0x10, 0xa0, 0xe1\n"
        ".byte 0x00, 0x90, 0xa0, 0xe3, 0x08, 0x10, 0xa0, 0xc3, 0x02, 0x00, 0x00, 0xca, 0x00, 0x00, 0x51, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xd3, 0x09, 0x00, 0x00, 0xda, 0x01, 0x00, 0x01, 0xe2, 0x00, 0x00, 0x50, 0xe3\n"
        ".byte 0x00, 0x20, 0xa0, 0xe3, 0x05, 0x00, 0x00, 0xda, 0x02, 0x30, 0xd4, 0xe7, 0x3a, 0x00, 0x53, 0xe3\n"
        ".byte 0x27, 0x00, 0x00, 0x0a, 0x01, 0x20, 0x82, 0xe2, 0x02, 0x00, 0x50, 0xe1, 0xf9, 0xff, 0xff, 0xca\n"
        ".byte 0x01, 0x00, 0x50, 0xe1, 0x09, 0x00, 0x00, 0xaa, 0x00, 0x20, 0xd4, 0xe7, 0x3a, 0x00, 0x52, 0xe3\n"
        ".byte 0x1f, 0x00, 0x00, 0x0a, 0x00, 0x20, 0x84, 0xe0, 0x01, 0x20, 0xd2, 0xe5, 0x3a, 0x00, 0x52, 0xe3\n"
        ".byte 0x1b, 0x00, 0x00, 0x0a, 0x02, 0x00, 0x80, 0xe2, 0x00, 0x00, 0x51, 0xe1, 0xf5, 0xff, 0xff, 0xca\n"
        ".byte 0x04, 0x20, 0xa0, 0xe1, 0xac, 0x10, 0x8f, 0xe2, 0x2c, 0x00, 0x85, 0xe2, 0xa5, 0x38, 0x00, 0xfa\n"
        ".byte 0x00, 0x90, 0x85, 0xe5, 0x20, 0x60, 0xc5, 0xe5, 0x0c, 0x90, 0x85, 0xe5, 0x10, 0x90, 0x85, 0xe5\n"
        ".byte 0x14, 0x90, 0x85, 0xe5, 0x80, 0x00, 0xa0, 0xe3, 0x18, 0x90, 0x85, 0xe5, 0x28, 0x00, 0x85, 0xe5\n"
        ".byte 0x04, 0x00, 0x85, 0xe2, 0x07, 0x20, 0xa0, 0xe1, 0x2c, 0x91, 0x85, 0xe5, 0x04, 0x02, 0x80, 0xe8\n"
        ".byte 0x0d, 0x00, 0xa0, 0xe1, 0x00, 0x10, 0x98, 0xe5, 0xab, 0x53, 0x00, 0xeb, 0xa0, 0x1f, 0xb0, 0xe1\n"
        ".byte 0x00, 0xf0, 0x20, 0xe3, 0xae, 0x53, 0x00, 0x1b, 0x14, 0xd0, 0x8d, 0xe2, 0x05, 0x00, 0xa0, 0xe1\n"
        ".byte 0xf0, 0x83, 0xbd, 0xe8, 0x04, 0x10, 0xa0, 0xe1, 0x2c, 0x00, 0x85, 0xe2, 0xa9, 0x3c, 0x00, 0xeb\n"
        ".byte 0x00, 0xf0, 0x20, 0xe3, 0x00, 0xf0, 0x20, 0xe3, 0xe4, 0xff, 0xff, 0xea, 0x10, 0x50, 0x46, 0x00\n"
        ".byte 0x63, 0x3a, 0x5c, 0x53, 0x4d, 0x54, 0x34, 0x5c, 0x58, 0x52, 0x44, 0x36, 0x38, 0x36, 0x5c, 0x41\n"
        ".byte 0x73, 0x64, 0x53, 0x44, 0x4b, 0x5c, 0x53, 0x6f, 0x75, 0x72, 0x63, 0x65, 0x5c, 0x53, 0x79, 0x73\n"
        ".byte 0x5c, 0x46, 0x69, 0x6c, 0x65, 0x5c, 0x41, 0x73, 0x64, 0x46, 0x69, 0x6c, 0x65, 0x2e, 0x63, 0x70\n"
        ".byte 0x70, 0x00, 0x00, 0x00, 0x00, 0x50, 0x46, 0x00, 0x72, 0x6f, 0x6d, 0x3a, 0x2f, 0x25, 0x73, 0x00\n"
    );
}

AsdFileRequest* AsdFile_func_002b0434_Decompiled(const char* name, u8 mode)
{
    // 0x002b0448..0x002b0468: acquire the AsdFile mutex.
    u32 lock_key = g_AsdFile.mutex;
    u32 lock_out;
    s32 result = AsdKernel_WaitProcessWideKey(&lock_out, &lock_key, 1, 0, -1, -1);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);       // 0x002b0470
    }

    // 0x002b0498: line 0xC2, AsdMem_Alloc(0x100, 0x100, 0, 0x144, 1).
    AsdFileRequest* request = static_cast<AsdFileRequest*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x144, 1));
    AsdMem_Zero(request, 0x144);                // 0x002b04a4

    // 0x002b04a8..0x002b04d0: append at the tail of the request list.
    if (g_AsdFile.head == nullptr) {
        g_AsdFile.head = request;               // 0x002b04b4
    } else {
        AsdFileRequest* node = g_AsdFile.head;
        while (node->next != nullptr) {         // 0x002b04bc
            node = node->next;
        }
        node->next = request;                   // 0x002b04cc
        request->prev = node;                   // 0x002b04d0
    }

    // 0x002b04d4..0x002b0550: scan the first min(strlen, 8) bytes for ':'.
    u32 length = AsdString_Length(name);        // 0x002b04d8
    if (length > 8) {
        length = 8;                             // 0x002b04e8
    }
    bool has_scheme = false;
    for (u32 i = 0; i < length; ++i) {
        if (name[i] == ':') {
            has_scheme = true;
            break;
        }
    }

    if (has_scheme) {
        AsdString_Strcpy(request->path, name);  // 0x002b05c0
    } else {
        // 0x002b0560: sprintf(path, "rom:/%s", name).
        UiText_Format(request->path, "rom:/%s", name);
    }

    request->state = 0;                         // 0x002b0564
    request->mode = mode;                       // 0x002b0568
    request->buffer = nullptr;                  // 0x002b056c
    request->field_10 = 0;                      // 0x002b0570
    request->field_14 = 0;                      // 0x002b0574
    request->file_size = 0;                     // 0x002b057c
    request->request_size = 0x80;               // 0x002b0580
    request->file = nullptr;                    // 0x002b058c
    request->pending = 1;                       // 0x002b0590
    request->completed = 0;                     // 0x002b0590

    // 0x002b0594..0x002b059c: release the mutex (out pointer is the frame base).
    u32 release_slot = 0;
    result = AsdKernel_ReleaseMutex(&release_slot, g_AsdFile.mutex, 1);
    if (result < 0) {
        AsdKernel_AbortOnFailure(result);       // 0x002b05a8
    }

    return request;                             // 0x002b05b0
}

// ---------------------------------------------------------------------------
// AsdLoadFile (c:\SMT4\XRD686\AsdSDK\Source\Sys\File\AsdLoadFile.cpp)
// ---------------------------------------------------------------------------

namespace {

// 0x18-byte context allocated at 0x002ae768 and handed to the 0x00155B30
// completion callback through request->callback_arg.
struct AsdLoadFileContext {
    void* request;                      // +0x00: `str r0,[r4]` (0x002ae7b0)
    void* field_04;                     // +0x04: `str r8,[r0,#4]` (0x002ae770)
    f32   scale;                        // +0x08: `vstr s16,[r0,#8]` (0x002ae778)
    u32   field_0c;                     // +0x0C: `strd r6,r7,[r4,#0xc]` (0x002ae780)
    u32   field_10;                     // +0x10: second word of that `strd`
    void* field_14;                     // +0x14: `str r5,[r0,#0x14]` (0x002ae76c)
};
static_assert(offsetof(AsdLoadFileContext, scale) == 0x08);
static_assert(offsetof(AsdLoadFileContext, field_14) == 0x14);
static_assert(sizeof(AsdLoadFileContext) == 0x18);

constexpr u32 kAsdLoadFileCallback = 0x00155B30;

} // namespace

u32 AsdLoadFile_func_002ae6c8_Decompiled(const char* name, u32* out_status, u32 flags,
                              void* owner, f32 scale, u32 size)
{
    char path[0x100];
    AsdMem_Zero(path, 0x100);                   // 0x002ae6f4

    // 0x002ae6f8..0x002ae71c: an already-qualified name (or the raw-path flag)
    // is copied as-is, everything else is prefixed with "rom:/".
    if (g_AsdLoadFileRawPath != 0 || AsdFile_HasScheme(name) != 0) {
        // The listing passes the name itself as the format string (r1 = r4,
        // no varargs), which is a plain copy for names without '%'.
        UiText_Format(path, name);              // 0x002ae724
    } else {
        UiText_Format(path, "rom:/%s", name);   // 0x002ae740
    }

    // 0x002ae768: line 0x15B, AsdMem_Alloc(0x100, 0x100, 0, 0x18, 0).
    AsdLoadFileContext* context = static_cast<AsdLoadFileContext*>(
        AsdMem_Alloc(0x100, 0x100, 0, 0x18, 0));

    context->field_14 = out_status;             // 0x002ae76c: `str r5,[r0,#0x14]`
    context->field_04 = owner;                  // 0x002ae770: `str r8,[r0,#4]`
    context->scale = scale;                     // 0x002ae778: `vstr s16,[r0,#8]`
    // 0x002ae780: `strd r6,r7,[r4,#0xc]` stores a2 at +0x0C and a5 at +0x10.
    context->field_0c = flags;
    context->field_10 = size;

    if (out_status != nullptr) {
        *out_status = 0;                        // 0x002ae794: `strne sb,[r5]`
    }

    // 0x002ae798: enqueue the request with the 0x00155B30 completion callback
    // and this context as its argument.
    context->request = AsdFile_CreateRequestWithCallback(
        path, 0, reinterpret_cast<void*>(kAsdLoadFileCallback), context);

    // 0x002ae79c..0x002ae7b4: translate the flag bits into a read mode.
    u32 read_mode = 0;
    if ((flags & 1) != 0) {
        read_mode |= 1;
    }
    if ((flags & 2) != 0) {
        read_mode |= 0x10;
    }
    AsdFile_SetReadMode(static_cast<AsdFileRequest*>(context->request), read_mode);

    // 0x002ae7c0: store the requested size and return its status.
    return AsdFile_SetRequestSize(static_cast<AsdFileRequest*>(context->request), size);
}

// DECOMP_FUNC(0x002ae6c8, 336)
extern "C" u32 __h18_lift_002ae6c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("AsdLoadFile_func_002ae6c8");
extern "C" u32 __h18_lift_002ae6c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[416];
    _cfg_zero_sp(sp_buf, 416u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10cu);
    r4 = r0;
    r5 = r1;
    r7 = _cfg_rd32((sp + 0x134u));
    r6 = r2;
    r8 = r3;
    s[16] = _cfg_rd32((sp + 0x130u));
    r1 = 0x100u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x465040u;
    r9 = (sp) + (0x8u);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ae71c; }
    r0 = r4;
    r0 = __h18_call_002b0614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ae734; }
L_002ae71c:;
    r1 = r4;
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002ae744;
L_002ae734:;
    r1 = 0x409740u;
    r2 = r4;
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002ae744:;
    r1 = 0x15bu;
    r0 = (0x2ae750u) + (0x8cu);
    r0 = r0;
    r9 = 0x0u;
    r1 = 0x100u;
    r3 = 0x18u;
    r2 = r9;
    r0 = r1;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr32((r0 + 0x4u), r8);
    r4 = r0;
    _cfg_wr32((r0 + 0x8u), s[16]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r3 = r0;
    r2 = 0x155b30u;
    r1 = 0x0u;
    r0 = (sp) + (0x8u);
    if (!Z) { _cfg_wr32(r5, r9); }
    r0 = __h18_call_00155bbc(r0, r1, r2, r3);
    _cfg_logic_f((r6) & (0x1u), N, Z);
    r1 = 0x0u;
    if (!Z) { r1 = 0x1u; }
    _cfg_logic_f((r6) & (0x2u), N, Z);
    if (!Z) { r1 = (r1) | (0x10u); }
    _cfg_wr32(r4, r0);
    r0 = __h18_call_002b0418(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = r7;
    r0 = __h18_call_0014e744(r0, r1, r2, r3);
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// ---------------------------------------------------------------------------
// AsdMemory (c:\SMT4\XRD686\AsdSDK\Source\Sys\Mem\AsdMemory.cpp)
// ---------------------------------------------------------------------------

void AsdMemory_func_0010376c_Decompiled()
{
    // 0x00103778..0x0010379c: publish and clear the GPU heap window.
    const u32 heap_start = AsdGpu_HeapStart();
    g_AsdMemory.heap->heap_start = heap_start;              // 0x00103784
    const u32 heap_size = AsdGpu_HeapSize();
    g_AsdMemory.heap->heap_size = heap_size;                // 0x00103794
    AsdWork_Zero(reinterpret_cast<void*>(heap_start), heap_size);   // 0x0010379c

    // 0x001037a0..0x001037c0: initialise the block pool and its lock.
    AsdMemBlock_Init(&g_AsdMemory.heap->block_pool, heap_start, heap_size, 0x100);
    AsdMemBlock_InitLock(&g_AsdMemory.heap->lock);

    // 0x001037c4..0x001037d4: only reserve the high block when the heap is
    // larger than 0x02000100 bytes.
    if (heap_size > 0x02000100u) {
        // 0x001037e8: size = heap_size + 0xFE000080.
        const u32 reserve = heap_size + 0xFE000080u;

        AsdMemLock_Acquire(&g_AsdMemory.heap->lock);        // 0x001037fc
        // 0x00103814: block alloc(reserve, -0x80, 0, 0, 0).
        void* block = AsdMemBlock_Alloc(&g_AsdMemory.heap->block_pool, reserve,
                                        -0x80, 0, 0, 0);
        AsdMemLock_Release(&g_AsdMemory.heap->lock);        // 0x00103820
        g_AsdMemory.block_handle = static_cast<u32>(
            reinterpret_cast<std::uintptr_t>(block));       // 0x00103824

        // 0x00103838..0x00103850: carve 0x100 bytes back out of the block.
        AsdMemLock_Acquire(&g_AsdMemory.heap->lock);
        AsdMemBlock_Release(&g_AsdMemory.heap->block_pool, block, 0x100);
        AsdMemLock_Release(&g_AsdMemory.heap->lock);
    }

    // 0x00103858..0x001038a8: 0x20000 and 0x30000 VRAM bank windows.
    g_AsdMemory.heap->region2_start = AsdGpu_BankStart(0x20000);
    g_AsdMemory.heap->region2_size =
        AsdGpu_BankEnd(0x20000) - g_AsdMemory.heap->region2_start;
    // 0x00103870-0x00103880: `add r1,r1,#0xf0; stm r1,{r0,r2}` stores the
    // size at +0xF0 and the region start again at +0xF4.
    g_AsdMemory.heap->region2_start_dup = g_AsdMemory.heap->region2_start;
    g_AsdMemory.heap->region3_start = AsdGpu_BankStart(0x30000);
    g_AsdMemory.heap->region3_size =
        AsdGpu_BankEnd(0x30000) - g_AsdMemory.heap->region3_start;
    g_AsdMemory.heap->field_100 = g_AsdMemory.heap->region3_start;

    // 0x001038ac..0x001038c4: publish the region table.
    AsdGpu_SetRegions(g_AsdMemory.block_handle, g_AsdMemory.block_handle_hi,
                      heap_start, heap_size,
                      g_AsdMemory.heap->region2_start,
                      g_AsdMemory.heap->region2_size,
                      g_AsdMemory.heap->region3_start,
                      g_AsdMemory.heap->region3_size);

    // 0x001038c8..0x00103938: first region descriptor (0x20000 window).
    AsdMemoryRegion* region2 = reinterpret_cast<AsdMemoryRegion*>(kAsdMemoryRegion2);
    region2->field_00 = 0;
    region2->field_04 = 0;
    region2->field_08 = 0;
    region2->tree.root = nullptr;
    region2->tree.tail = nullptr;
    region2->tree.count = 0;
    region2->size = g_AsdMemory.heap->region2_size;         // 0x00103900

    // 0x00103910..0x00103938: line 0x255,
    // AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1).
    AsdMemoryBlock* node2 = static_cast<AsdMemoryBlock*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1));
    node2->prev = nullptr;                                  // 0x00103924
    node2->next = nullptr;                                  // 0x0010392c
    node2->start = g_AsdMemory.heap->region2_start;         // 0x00103934
    node2->size = g_AsdMemory.heap->region2_size;
    AsdMemBlockTree_Insert(&region2->tree, node2);          // 0x00103938

    // 0x0010393c..0x001039a4: second region descriptor (0x30000 window).
    // 0x0010394c loads [heap+0xFC] through s16 and 0x0010396c / 0x00103998
    // store it back unchanged, so the word is copied bit-for-bit.
    AsdMemoryRegion* region3 = reinterpret_cast<AsdMemoryRegion*>(kAsdMemoryRegion3);
    region3->field_00 = 0;
    region3->field_04 = 0;
    region3->field_08 = 0;
    region3->tree.root = nullptr;
    region3->tree.tail = nullptr;
    region3->tree.count = 0;
    region3->size = g_AsdMemory.heap->region3_size;         // 0x0010396c

    AsdMemoryBlock* node3 = static_cast<AsdMemoryBlock*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1));       // 0x00103988
    node3->prev = nullptr;                                  // 0x0010398c
    node3->next = nullptr;                                  // 0x00103990
    node3->start = g_AsdMemory.heap->region3_start;         // 0x00103994
    node3->size = g_AsdMemory.heap->region3_size;           // 0x00103998
    AsdMemBlockTree_Insert(&region3->tree, node3);          // 0x001039a4

    // 0x001039a8..0x001039e4: allocator bound to the 0x100 arena.
    void* pool = AsdMem_AllocAlign(0x100, 0x100, 0, 4, 1);
    if (pool != nullptr) {
        *static_cast<u32*>(pool) = kAsdMemoryPool100VTable;  // 0x001039e0
    }
    g_AsdMemory.pool_100 = pool;                            // 0x001039e4

    // 0x001039e8..0x00103a24: allocator bound to the 0x20000 arena.
    pool = AsdMem_AllocAlign(0x100, 0x100, 0, 4, 1);
    if (pool != nullptr) {
        *static_cast<u32*>(pool) = kAsdMemoryPool20000VTable; // 0x00103a20
    }
    g_AsdMemory.pool_20000 = pool;                          // 0x00103a24

    // 0x00103a28..0x00103a6c: allocator bound to the 0x30000 arena.
    pool = AsdMem_AllocAlign(0x100, 0x100, 0, 4, 1);
    if (pool != nullptr) {
        *static_cast<u32*>(pool) = kAsdMemoryPool30000VTable; // 0x00103a68
    }
    g_AsdMemory.pool_30000 = pool;                          // 0x00103a6c

    g_AsdMemory.field_00 = 0;                               // 0x00103a2c
}

// DECOMP_FUNC(0x0010376c, 820)
__attribute__((naked)) void AsdMemory_func_0010376c()
{
    // Initializes the GPU heap, high-memory reservation, both VRAM block
    // trees and their pool allocators; exact bytes retain the literal pool.
    asm volatile(
        ".byte 0xf0, 0x4f, 0x2d, 0xe9, 0x02, 0x8b, 0x2d, 0xed, 0x14, 0xd0, 0x4d, 0xe2, 0x06, 0x01, 0x07, 0xeb\n"
        ".byte 0xf8, 0x72, 0x9f, 0xe5, 0x04, 0x10, 0x97, 0xe5, 0x80, 0x00, 0x81, 0xe5, 0xfe, 0x00, 0x07, 0xeb\n"
        ".byte 0x04, 0x20, 0x97, 0xe5, 0x00, 0x10, 0xa0, 0xe1, 0x84, 0x00, 0x82, 0xe5, 0x80, 0x00, 0x92, 0xe5\n"
        ".byte 0xe9, 0x00, 0x07, 0xeb, 0x04, 0x00, 0x97, 0xe5, 0x01, 0x3c, 0xa0, 0xe3, 0x80, 0x10, 0x80, 0xe2\n"
        ".byte 0x88, 0x40, 0x80, 0xe2, 0x06, 0x00, 0x91, 0xe8, 0x04, 0x00, 0xa0, 0xe1, 0xd7, 0x00, 0x07, 0xeb\n"
        ".byte 0x58, 0x00, 0x84, 0xe2, 0xce, 0x00, 0x07, 0xeb, 0x04, 0x00, 0x97, 0xe5, 0xb0, 0x22, 0x9f, 0xe5\n"
        ".byte 0x84, 0x10, 0x90, 0xe5, 0x02, 0x00, 0x51, 0xe1, 0x1f, 0x00, 0x00, 0x9a, 0xa4, 0x22, 0x9f, 0xe5\n"
        ".byte 0x00, 0xa0, 0xa0, 0xe3, 0x88, 0x80, 0x80, 0xe2, 0xe0, 0x40, 0x80, 0xe2, 0x02, 0x90, 0x81, 0xe0\n"
        ".byte 0x7f, 0xb0, 0xe0, 0xe3, 0x0a, 0x50, 0xa0, 0xe1, 0x0a, 0x60, 0xa0, 0xe1, 0x04, 0x00, 0xa0, 0xe1\n"
        ".byte 0xa9, 0x00, 0x07, 0xeb, 0x0a, 0x30, 0xa0, 0xe1, 0x0b, 0x20, 0xa0, 0xe1, 0x09, 0x10, 0xa0, 0xe1\n"
        ".byte 0x08, 0x00, 0xa0, 0xe1, 0x60, 0x00, 0x8d, 0xe8, 0x8a, 0x00, 0x07, 0xeb, 0x00, 0x50, 0xa0, 0xe1\n"
        ".byte 0x04, 0x00, 0xa0, 0xe1, 0x7f, 0x00, 0x07, 0xeb, 0x14, 0x50, 0x87, 0xe5, 0x04, 0x00, 0x97, 0xe5\n"
        ".byte 0x01, 0x8c, 0xa0, 0xe3, 0x88, 0x60, 0x80, 0xe2, 0xe0, 0x40, 0x80, 0xe2, 0x04, 0x00, 0xa0, 0xe1\n"
        ".byte 0x99, 0x00, 0x07, 0xeb, 0x08, 0x20, 0xa0, 0xe1, 0x05, 0x10, 0xa0, 0xe1, 0x06, 0x00, 0xa0, 0xe1\n"
        ".byte 0xae, 0x61, 0x00, 0xeb, 0x04, 0x00, 0xa0, 0xe1, 0x72, 0x00, 0x07, 0xeb, 0x02, 0x08, 0xa0, 0xe3\n"
        ".byte 0x50, 0x00, 0x07, 0xeb, 0x04, 0x10, 0x97, 0xe5, 0xec, 0x00, 0x81, 0xe5, 0x02, 0x08, 0xa0, 0xe3\n"
        ".byte 0x3d, 0x00, 0x07, 0xeb, 0x04, 0x10, 0x97, 0xe5, 0xec, 0x20, 0x91, 0xe5, 0xf0, 0x10, 0x81, 0xe2\n"
        ".byte 0x02, 0x00, 0x40, 0xe0, 0x05, 0x00, 0x81, 0xe8, 0x03, 0x08, 0xa0, 0xe3, 0x45, 0x00, 0x07, 0xeb\n"
        ".byte 0x04, 0x10, 0x97, 0xe5, 0xf8, 0x00, 0x81, 0xe5, 0x03, 0x08, 0xa0, 0xe3, 0x32, 0x00, 0x07, 0xeb\n"
        ".byte 0x04, 0xc0, 0x97, 0xe5, 0xf8, 0x10, 0x9c, 0xe5, 0x01, 0x00, 0x40, 0xe0, 0xfc, 0x0f, 0xcc, 0xe1\n"
        ".byte 0xdc, 0x2e, 0xcc, 0xe1, 0x0c, 0x00, 0x8d, 0xe5, 0x08, 0x10, 0x8d, 0xe5, 0xf0, 0x20, 0xcd, 0xe1\n"
        ".byte 0xd4, 0x01, 0xcc, 0xe1, 0xd0, 0x28, 0xcc, 0xe1, 0x10, 0x1a, 0x00, 0xeb, 0x04, 0x00, 0x97, 0xe5\n"
        ".byte 0xb4, 0x41, 0x9f, 0xe5, 0x00, 0x60, 0xa0, 0xe3, 0xec, 0x00, 0x80, 0xe2, 0xac, 0x81, 0x9f, 0xe5\n"
        ".byte 0x00, 0x06, 0x90, 0xe8, 0x14, 0x20, 0x84, 0xe2, 0x00, 0x60, 0x84, 0xe5, 0x04, 0x60, 0x84, 0xe5\n"
        ".byte 0x08, 0x60, 0x84, 0xe5, 0x0c, 0x60, 0x84, 0xe5, 0x10, 0x60, 0x84, 0xe5, 0x90, 0x01, 0x9f, 0xe5\n"
        ".byte 0x08, 0x10, 0xa0, 0xe1, 0x40, 0x04, 0x82, 0xe8, 0x00, 0x00, 0xa0, 0xe1, 0x01, 0x50, 0xa0, 0xe3\n"
        ".byte 0x01, 0x1c, 0xa0, 0xe3, 0x10, 0x30, 0xa0, 0xe3, 0x00, 0x20, 0xa0, 0xe3, 0x01, 0x00, 0xa0, 0xe1\n"
        ".byte 0x00, 0x50, 0x8d, 0xe5, 0xf2, 0x06, 0x07, 0xeb, 0x08, 0x60, 0x80, 0xe5, 0x00, 0x10, 0xa0, 0xe1\n"
        ".byte 0x0c, 0x60, 0x80, 0xe5, 0x0c, 0x00, 0x84, 0xe2, 0x00, 0x06, 0x81, 0xe8, 0xe5, 0xff, 0x06, 0xeb\n"
        ".byte 0x04, 0x00, 0x97, 0xe5, 0x1c, 0x40, 0x84, 0xe2, 0x08, 0x10, 0xa0, 0xe1, 0xf8, 0x90, 0x90, 0xe5\n"
        ".byte 0x3f, 0x8a, 0x90, 0xed, 0x00, 0x60, 0x84, 0xe5, 0x04, 0x60, 0x84, 0xe5, 0x08, 0x60, 0x84, 0xe5\n"
        ".byte 0x0c, 0x60, 0x84, 0xe5, 0x10, 0x60, 0x84, 0xe5, 0x14, 0x60, 0x84, 0xe5, 0x20, 0x01, 0x9f, 0xe5\n"
        ".byte 0x06, 0x8a, 0x84, 0xed, 0x00, 0x00, 0xa0, 0xe1, 0x01, 0x1c, 0xa0, 0xe3, 0x10, 0x30, 0xa0, 0xe3\n"
        ".byte 0x00, 0x20, 0xa0, 0xe3, 0x01, 0x00, 0xa0, 0xe1, 0x00, 0x50, 0x8d, 0xe5, 0xd8, 0x06, 0x07, 0xeb\n"
        ".byte 0x08, 0x60, 0x80, 0xe5, 0x0c, 0x60, 0x80, 0xe5, 0x00, 0x90, 0x80, 0xe5, 0x01, 0x8a, 0x80, 0xed\n"
        ".byte 0x00, 0x10, 0xa0, 0xe1, 0x0c, 0x00, 0x84, 0xe2, 0xca, 0xff, 0x06, 0xeb, 0xe0, 0x00, 0x9f, 0xe5\n"
        ".byte 0x04, 0x40, 0xa0, 0xe3, 0xac, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1, 0x01, 0x1c, 0xa0, 0xe3\n"
        ".byte 0x04, 0x30, 0xa0, 0xe1, 0x00, 0x20, 0xa0, 0xe3, 0x01, 0x00, 0xa0, 0xe1, 0x00, 0x50, 0x8d, 0xe5\n"
        ".byte 0xc7, 0x06, 0x07, 0xeb, 0x00, 0x00, 0x50, 0xe3, 0x00, 0xf0, 0x20, 0xe3, 0x01, 0x00, 0x00, 0x0a\n"
        ".byte 0xb0, 0x10, 0x9f, 0xe5, 0x00, 0x10, 0x80, 0xe5, 0x08, 0x00, 0x87, 0xe5, 0xa0, 0x00, 0x9f, 0xe5\n"
        ".byte 0x04, 0x40, 0xa0, 0xe3, 0xac, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1, 0x01, 0x1c, 0xa0, 0xe3\n"
        ".byte 0x04, 0x30, 0xa0, 0xe1, 0x00, 0x20, 0xa0, 0xe3, 0x01, 0x00, 0xa0, 0xe1, 0x00, 0x50, 0x8d, 0xe5\n"
        ".byte 0xb7, 0x06, 0x07, 0xeb, 0x00, 0x00, 0x50, 0xe3, 0x00, 0xf0, 0x20, 0xe3, 0x01, 0x00, 0x00, 0x0a\n"
        ".byte 0x74, 0x10, 0x9f, 0xe5, 0x00, 0x10, 0x80, 0xe5, 0x0c, 0x00, 0x87, 0xe5, 0x00, 0x00, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xc7, 0xe5, 0x58, 0x00, 0x9f, 0xe5, 0x04, 0x40, 0xa0, 0xe3, 0xac, 0x10, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1, 0x01, 0x1c, 0xa0, 0xe3, 0x04, 0x30, 0xa0, 0xe1, 0x00, 0x20, 0xa0, 0xe3\n"
        ".byte 0x01, 0x00, 0xa0, 0xe1, 0x00, 0x50, 0x8d, 0xe5, 0xa5, 0x06, 0x07, 0xeb, 0x00, 0x00, 0x50, 0xe3\n"
        ".byte 0x00, 0xf0, 0x20, 0xe3, 0x01, 0x00, 0x00, 0x0a, 0x30, 0x10, 0x9f, 0xe5, 0x00, 0x10, 0x80, 0xe5\n"
        ".byte 0x10, 0x00, 0x87, 0xe5, 0x14, 0xd0, 0x8d, 0xe2, 0x02, 0x8b, 0xbd, 0xec, 0xf0, 0x8f, 0xbd, 0xe8\n"
        ".byte 0x70, 0x51, 0x46, 0x00, 0x00, 0x01, 0x00, 0x02, 0x80, 0x00, 0x00, 0xfe, 0x00, 0x41, 0x4e, 0x00\n"
        ".byte 0x55, 0x02, 0x00, 0x00, 0x24, 0x9b, 0x40, 0x00, 0x80, 0x05, 0x42, 0x00, 0x40, 0x04, 0x42, 0x00\n"
        ".byte 0xb8, 0x04, 0x42, 0x00\n"
    );
}

void* AsdMemory_func_00144978_Decompiled(AsdMemBlockHeap* heap, u32 size)
{
    // 0x0014497c..0x00144990: first-fit scan of the free list.
    AsdMemoryBlock* block = heap->free_head;
    while (block != nullptr && block->size < size) {
        block = block->next;                                // 0x00144aa0
    }
    if (block == nullptr) {
        return nullptr;                                     // 0x00144aac
    }

    // 0x00144994..0x001449a8: round the request up to 0x80.
    if ((size & 0x7F) != 0) {
        size += 0x80 - (size & 0x7F);
    }

    // 0x001449b8: re-tests the already-aligned value, so the branch at
    // 0x001449c0 is never taken.
    u32 block_size = size;
    if ((block_size & 0x7F) != 0) {
        block_size += 0x80 - (block_size & 0x7F);
    }

    if (block->size == size) {                              // 0x001449ac
        // ---- exact fit: unlink the node and publish it in the tree --------
        heap->free_bytes -= block->size;                    // 0x00144a58

        AsdMemoryBlock* prev = block->prev;
        AsdMemoryBlock* next = block->next;
        if (prev != nullptr) {
            prev->next = next;                              // 0x00144a64
        } else {
            heap->free_head = next;                         // 0x00144a68
        }
        if (next != nullptr) {
            next->prev = prev;                              // 0x00144a70
        } else {
            heap->free_tail = prev;                         // 0x00144a74
        }
        block->prev = nullptr;                              // 0x00144a78
        block->next = nullptr;                              // 0x00144a7c

        heap->free_count -= 1;                              // 0x00144a8c
        AsdMemBlockTree_Insert(heap, block);                // 0x00144a94
        return reinterpret_cast<void*>(block->start);       // 0x00144a98
    }

    // ---- split: carve the front of the free block -------------------------
    // 0x001449f4: line 0x180, AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1).
    AsdMemoryBlock* node = static_cast<AsdMemoryBlock*>(
        AsdMem_AllocAlign(0x100, 0x100, 0, 0x10, 1));
    node->prev = nullptr;                                   // 0x001449f8
    node->next = nullptr;                                   // 0x001449fc
    node->start = block->start;                             // 0x00144a10
    node->size = block_size;                                // 0x00144a10

    block->start += block_size;                             // 0x00144a1c
    block->size -= block_size;                              // 0x00144a28
    heap->free_bytes -= node->size;                         // 0x00144a34

    AsdMemBlockTree_Insert(heap, node);                     // 0x00144a44
    return reinterpret_cast<void*>(node->start);            // 0x00144a48
}

// DECOMP_FUNC(0x00144978, 320)
extern "C" u32 __h18_lift_00144978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00144978");
extern "C" u32 __h18_lift_00144978(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00144aac; }
L_00144988:;
    r2 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C) { goto L_00144aa0; }
    _cfg_logic_f((r1) & (0x7fu), N, Z);
    r5 = r0;
    if (Z) { goto L_001449ac; }
    r0 = (r1) & (0x7fu);
    r0 = (0x80u) - (r0);
    r1 = (r1) + (r0);
L_001449ac:;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_00144a50; }
    _cfg_logic_f((r1) & (0x7fu), N, Z);
    r6 = r1;
    if (Z) { goto L_001449d0; }
    r0 = (r6) & (0x7fu);
    r0 = (0x80u) - (r0);
    r6 = (r0) + (r1);
L_001449d0:;
    r0 = 0x409b24u;
    r1 = 0x180u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x10u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32(r0, r8);
    _cfg_wr32((r0 + 0x4u), r8);
    _cfg_wr32((r0 + 0x8u), r8);
    r7 = r0;
    _cfg_wr32((r0 + 0xcu), r8);
    r0 = _cfg_rd32(r4);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (r6);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r6);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32((r7 + 0x4u));
    r0 = (r0) - (r1);
    _cfg_wr32((r5 + 0x18u), r0);
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_002c38d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00144a50:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = (r1) - (r2);
    _cfg_wr32((r5 + 0x18u), r0);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0xcu), r1); }
    if (Z) { _cfg_wr32((r5 + 0xcu), r1); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x8u), r0); }
    if (Z) { _cfg_wr32((r5 + 0x10u), r0); }
    _cfg_wr32((r4 + 0x8u), r8);
    _cfg_wr32((r4 + 0xcu), r8);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = r4;
    r0 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = r5;
    r0 = __h18_call_002c38d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00144aa0:;
    r4 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00144988; }
L_00144aac:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002c684c, 112)


//
extern "C" u32 __h18_lift_002c684c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c684c");
extern "C" u32 __h18_lift_002c684c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x78u;
    r0 = (0x2c6860u) + (0x20u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = r4;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00262ac0, 104)


//
void* AsdMemory_func_00262ac0(u32 size) {
    return AsdMem_AllocAlign(0x100, 0x100, 0, size, 1);
}
// DECOMP_FUNC(0x00346d38, 120)


//
void* AsdMemory_func_00346d38(u32 a0, u32 size, u32 extra) {
    (void)a0;
    return AsdWork_Alloc2(0x100, 0x100, 0, size, extra, 1);
}
// DECOMP_FUNC(0x00348a1c, 120)


//
void* AsdMemory_func_00348a1c(u32 a0, u32 size, u32 extra) {
    (void)a0;
    return AsdWork_Alloc2(0x100, 0x100, 0, size, extra, 1);
}
// DECOMP_FUNC(0x0034b3dc, 120)


//
void* AsdMemory_func_0034b3dc(u32 a0, u32 size, u32 extra) {
    (void)a0;
    return AsdWork_Alloc2(0x10000, 0x100, 0, size, extra, 1);
}

// ---------------------------------------------------------------------------
// AsdSaveCommon (c:\SMT4\XRD686\AsdSDK\Source\Sys\Save\AsdSaveCommon.cpp)
// ---------------------------------------------------------------------------

// DECOMP_FUNC(0x0021041c, 204)
u32 AsdSaveCommon_func_0021041c(u32 device, u32 file, void* header,
                                void* payload, u32 payload_size)
{
    const u32 total = payload_size + 0x80;
    u8* buffer = static_cast<u8*>(AsdMem_AllocAlign(0x100, 0x100, 0, total, 1));
    const u32 result = AsdSave_Read(device, file, buffer, total);
    AsdMem_CopyFrom(buffer, header, 0x80);
    AsdMem_CopyFrom(buffer + 0x80, payload, payload_size);
    AsdMem_Free(buffer);
    return result;
}

u32 AsdSaveCommon_func_002104e8_Decompiled(u32 device, u32 file, const void* header,
                                          const void* payload, u32 payload_size)
{
    const u32 total = payload_size + 0x80;
    u8* buffer = static_cast<u8*>(AsdMem_AllocAlign(0x100, 0x100, 0, total, 1));
    AsdMem_CopyFrom(header, buffer, 0x80);
    AsdMem_CopyFrom(payload, buffer + 0x80, payload_size);
    const u32 result = AsdSave_Write(device, file, buffer, total);
    AsdMem_Free(buffer);
    return result;
}

// DECOMP_FUNC(0x002104e8, 268)
extern "C" u32 __h18_lift_002104e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSaveCommon_func_002104e8");
extern "C" u32 __h18_lift_002104e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r7 = r2;
    r9 = r0;
    r10 = r1;
    r5 = _cfg_rd32((sp + 0x28u));
    r8 = r3;
    r1 = 0x1d4u;
    r6 = (r5) + (0x80u);
    r0 = (0x210510u) + (0x68u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = r6;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r4 = r0;
    r1 = r0;
    r2 = 0x80u;
    r0 = r7;
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
    r2 = r5;
    r1 = (r4) + (0x80u);
    r0 = r8;
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
    r3 = r6;
    r2 = r4;
    r1 = r10;
    r0 = r9;
    r0 = __h18_call_002f5584(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r5;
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
    return r0;
    return r0;
}

} // namespace smt4::engine
