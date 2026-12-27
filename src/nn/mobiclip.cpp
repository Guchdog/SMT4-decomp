#include "nn/mobiclip.h"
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

extern "C" u32 __h18_call_0011bd78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011bd78"); // 0x0011bd78
extern "C" u32 __h18_call_0011be44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011be44"); // 0x0011be44
extern "C" u32 __h18_call_0011cb3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011cb3c"); // 0x0011cb3c
extern "C" u32 __h18_call_002b5a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002b5a04"); // 0x002b5a04
extern "C" u32 __h18_call_002bce38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce38"); // 0x002bce38
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002bcf34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bcf34"); // 0x002bcf34
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c3b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c3b1c"); // 0x002c3b1c
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_0034e64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("helper_S4AudioDevice_func_0034e64c"); // 0x0034e64c
extern "C" u32 __h18_call_0034ef48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0034ef48"); // 0x0034ef48
extern "C" u32 __h18_call_00351b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00351b7c"); // 0x00351b7c
extern "C" u32 __h18_call_0035a52c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0035a52c"); // 0x0035a52c
extern "C" u32 __h18_call_003f5a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f5a3c"); // 0x003f5a3c
extern "C" u32 __h18_call_003f5e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f5e08"); // 0x003f5e08
extern "C" u32 __h18_call_003f61f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f61f0"); // 0x003f61f0
extern "C" u32 __h18_call_003f6318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f6318"); // 0x003f6318
extern "C" u32 __h18_call_003f674c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f674c"); // 0x003f674c
extern "C" u32 __h18_call_003f6c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f6c40"); // 0x003f6c40



extern "C" u32 __h18_call_0025b978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b978"); // 0x0025b978
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978


// ---------------------------------------------------------------------------
// Observed call targets (addresses are the branch targets in code.bin)
// ---------------------------------------------------------------------------

extern "C" {
    // Allocators / heap helpers
    void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);         // 0x002c4b84
    void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);    // 0x002c54f0
    void  AsdMem_Zero(void* ptr, u32 size);                                 // 0x002c4b30
    void  AsdMem_Free(void* ptr);                                           // 0x002c4360
    void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag); // 0x002c34a4
    void  AsdMemBlock_Init(void* heap, u32 start, u32 size, u32 align);     // 0x002c3b1c
    void  AsdMemBlock_InitLock(void* lock);                                 // 0x002c3b00
    void  AsdHeap_Init(void* heap, void* buffer, u32 size);                 // 0x002bcf34
    void* AsdMem_AllocFlags(u32 size, u32 flags);                           // 0x002b76e8

    // Kernel helpers
    s32   AsdThread_Create(void* out, const void* desc, void* entry, void* arg,
                           u32 stack_size, u32 priority, s32 processor);    // 0x002bce50
    void  AsdKernel_AbortOnFailure(s32 result);                             // 0x002c5468
    s32   AsdEvent_Create(void* out, u32 flag);                             // 0x002b5a04

    // Synchronisation / object helpers
    void  AsdSync_Set(void* sync, u32 value);                               // 0x002c541c
    void  AsdSync_Reset(void* sync);                                        // 0x002c4244
    void  AsdDecoder_Reset(void* decoder);                                  // 0x0034ef48

    // Scene-node state check (the factories live in engine/asd_symbols.h).
    u32   AsdNode_HasState();                                               // 0x0025b978

    // String / format helpers
    void  UiText_Format(char* dst, const char* fmt, ...);                   // 0x002be7fc

    // nn SDK callback publication.  Each stores the (r0,r1) pair in a
    // dedicated global table slot.
    void  nn_sdk_func_003f61f0(void* fn0, void* fn1);                        // 0x003f61f0
    void  nn_sdk_func_003f674c(void* fn0, void* fn1);                        // 0x003f674c
    void  nn_sdk_func_003f6318(void* fn0, void* fn1);                        // 0x003f6318
    void  nn_sdk_func_003f5a3c(void* fn0, void* fn1);                        // 0x003f5a3c
    void  nn_sdk_func_003f5e08(void* fn0, void* fn1);                        // 0x003f5e08
    void  nn_sdk_func_003f6c40(void* fn0, void* fn1);                        // 0x003f6c40

    // Mobiclip display / audio bring-up.  The mixer/stream entry points are
    // declared once in engine/asd_symbols.h.
    void  nn_sdk_func_00351b7c();                                           // 0x00351b7c
    void  AsdSound_InitDsp();                                               // 0x0011bd78
    u32   nn_sdk_func_0035a52c(void* data, u32 size, u32 a2, u32 a3);        // 0x0035a52c
    s32   AsdEvent_Signal(u32 event);                                       // inline `svc #0x18` (0x0034e1f8)
}

namespace smt4::nn {

MobiclipProcessGlobal g_MobiclipProcess{};              // 0x0044d048

// The shipped pointer table at 0x0044d060 is .data; only its address and the
// per-index load (`ldr r3,[r0,r5,lsl #2]`, 0x002ef75c) are observed.  The
// index checks that follow compare against 0x18/0x19, and 0x10/0x0d/0x0b are
// handled as special cases, so the table must have at least 0x1a slots.  The
// contents of every slot are unproven; they stay null until extracted.
const char* g_MobiclipMovieNames[0x1A] = {};

S4FsReaderGlobal g_S4FsReader{};                        // 0x0044d130
S4AudioDevice g_S4AudioDevice{};                        // 0x0044d0f8
u8 g_S4AudioThread[0x08]{};                             // 0x0044d128
S4PlayerGlobal g_S4Player{};                            // 0x0044d158

// Opaque arena objects whose addresses are the only observed facts.  They are
// passed to AsdMemBlock_Init (0x002c3b1c), which writes the block list in place:
// `add r0,r0,#0x18; bl ...; str r0,[r4,#0x54]` at 0x002c3b28-0x002c3b3c stores
// a pointer at +0x54..+0x57, so each object is 0x58 bytes.  The shipped
// addresses are exactly 0x58 apart (0x004c3828, 0x004c3880, 0x004c38d8,
// 0x004c3930, 0x004c3988, 0x004c39e0).
alignas(8) u8 g_MobiclipArena0[0x58]{};                 // 0x004c3828
alignas(8) u8 g_MobiclipArena1[0x58]{};                 // 0x004c3880
alignas(8) u8 g_MobiclipArena2[0x58]{};                 // 0x004c39e0
alignas(8) u8 g_MobiclipArena3[0x58]{};                 // 0x004c38d8
alignas(8) u8 g_MobiclipArena4[0x58]{};                 // 0x004c3930
alignas(8) u8 g_MobiclipArena5[0x58]{};                 // 0x004c3988

u8 g_MobiclipControlFlag = 0;                           // 0x0044d020: `strb r0,[r1]` (0x0017fccc)
alignas(8) u8 g_MobiclipLock[0x0C]{};                   // 0x004c40f8: r0 of 0x002c3b00 (0x0034e708)
alignas(8) u8 g_MobiclipAudioBuffer[0x18]{};            // 0x004c3a38: r0 of the tail call (0x0017fd2c)

namespace {

// Thread entry points / descriptor callbacks copied verbatim.
constexpr u32 kS4FsReaderEntry = 0x0034e230;
constexpr u32 kS4FsReaderDesc0 = 0x003f7100;
constexpr u32 kS4FsReaderDesc1 = 0x003f7224;
constexpr u32 kS4FsReaderDesc2 = 0x003f71b8;
constexpr u32 kS4AudioDeviceEntry = 0x0034e928;
constexpr u32 kS4AudioDeviceDesc0 = 0x00123bac;
constexpr u32 kS4AudioDeviceDesc1 = 0x00123bd8;
constexpr u32 kS4AudioDeviceDesc2 = 0x00123bc8;
constexpr u32 kS4PlayerEntry = 0x0034fda4;
constexpr u32 kS4PlayerDesc0 = 0x003f7110;
constexpr u32 kS4PlayerDesc1 = 0x003f7228;
constexpr u32 kS4PlayerDesc2 = 0x003f71c4;

// Register pairs published by MobiclipCtrl_func_0017fb6c.
struct CallbackPair {
    u32 first;
    u32 second;
};

CallbackPair MobiclipCtrl_Callbacks[] = {
    {0x001c2a14, 0x001a0e50},           // 0x0017fcd4/0x0017fcd0
    {0x00203b64, 0x001df7b0},           // 0x0017fce0/0x0017fcdc
    {0x001ffaa8, 0x001dbb34},           // 0x0017fcec/0x0017fce8
    {0x001ffaa8, 0x001dbb34},           // 0x0017fcf8/0x0017fcf4
    {0x001ffaa8, 0x001dbb34},           // 0x0017fd04/0x0017fd00
    {0x001a0e70, 0x0018bf34},           // 0x0017fd10/0x0017fd0c
};

}
// DECOMP_FUNC(0x0017fb6c, 584)
 // namespace

// ---------------------------------------------------------------------------
// MobiclipCtrl (0x0017FB6C)
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_0017fb6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("MobiclipCtrl_func_0017fb6c");
extern "C" u32 __h18_lift_0017fb6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0xc6u;
    r0 = (0x17fb7cu) + (0x1bcu);
    r0 = r0;
    r4 = 0x1u;
    r3 = 0x240000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c3828u;
    r2 = 0x240000u;
    r3 = 0x100u;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r1 = 0xc9u;
    r0 = (0x17fbb8u) + (0x180u);
    r0 = r0;
    r3 = 0x80000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c3880u;
    r2 = 0x80000u;
    r3 = 0x100u;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r1 = 0xccu;
    r0 = (0x17fbf0u) + (0x148u);
    r0 = r0;
    r3 = 0x400000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c39e0u;
    r2 = 0x400000u;
    r3 = 0x100u;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r1 = 0xcfu;
    r0 = (0x17fc28u) + (0x110u);
    r0 = r0;
    r3 = 0x100000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c38d8u;
    r2 = 0x100000u;
    r3 = 0x0u;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r1 = 0xd2u;
    r0 = (0x17fc60u) + (0xd8u);
    r0 = r0;
    r3 = 0x8000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c3930u;
    r2 = 0x8000u;
    r3 = 0x0u;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r1 = 0xd5u;
    r0 = (0x17fc98u) + (0xa0u);
    r0 = r0;
    r3 = 0x90000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c3988u;
    r2 = 0x90000u;
    r3 = 0x0u;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r1 = 0x44d020u;
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
    r1 = 0x1a0e50u;
    r0 = 0x1c2a14u;
    r0 = __h18_call_003f61f0(r0, r1, r2, r3);
    r1 = 0x1df7b0u;
    r0 = 0x203b64u;
    r0 = __h18_call_003f674c(r0, r1, r2, r3);
    r1 = 0x1dbb34u;
    r0 = 0x1ffaa8u;
    r0 = __h18_call_003f6318(r0, r1, r2, r3);
    r1 = 0x1dbb34u;
    r0 = 0x1ffaa8u;
    r0 = __h18_call_003f5a3c(r0, r1, r2, r3);
    r1 = 0x1dbb34u;
    r0 = 0x1ffaa8u;
    r0 = __h18_call_003f5e08(r0, r1, r2, r3);
    r1 = 0x18bf34u;
    r0 = 0x1a0e70u;
    r0 = __h18_call_003f6c40(r0, r1, r2, r3);
    r0 = __h18_call_00351b7c(r0, r1, r2, r3);
    sp = (sp) + (0x4u);
    r3 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r2 = r3;
    r0 = 0x4c3a38u;
    r1 = 0x1u;
    return __h18_call_0034e64c(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x002ef664, 432)


// ---------------------------------------------------------------------------
// MobiclipCtrlProcess (0x002EF664)
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_002ef664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("MobiclipCtrlProcess_func_002ef664");
extern "C" u32 __h18_lift_002ef664(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    r0 = 0x404f30u;
    sp = (sp) - (0x44u);
    r1 = 0x20cu;
    r0 = r0;
    r8 = 0x1u;
    r1 = 0x100u;
    r3 = 0x74u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x44d048u;
    r4 = r0;
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = 0x74u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x1dd178u;
    r0 = 0x2fea58u;
    r7 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r0 = 0x404f28u;
    r2 = r3;
    r1 = 0x2u;
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r9 = 0x2016ccu;
    r7 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x404f1cu;
    r3 = r7;
    r2 = r7;
    r1 = 0x7au;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x404f10u;
    r1 = 0xd8u;
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = __h18_call_0025b978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x9u; }
    if (!Z) { _cfg_wr32((r4 + 0x10u), r1); }
    if (!Z) { goto L_002ef7d8; }
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ef7c0; }
    r0 = 0x44d060u;
    r2 = 0x404f84u;
    r3 = _cfg_rd32((r0 + (r5 << 2u)));
    r1 = (r2) - (0x10u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = sp;
    r0 = (r4) + (0x1bu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    s[0] = 0x0u;
    _cfg_wr8((r4 + 0x5bu), r7);
    _cfg_wr8((r4 + 0x18u), r7);
    _cfg_wr32((r4 + 0x6cu), s[0]);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x70u), r7);
    if (Z) { _cfg_wr8((r4 + 0x18u), r8); }
    if (Z) { goto L_002ef7d8; }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x19u, N, Z, C, V); }
    if (Z) { goto L_002ef7d4; }
    (void)_cfg_sub_f(r5, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0xdu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V); }
    if (Z) { goto L_002ef7d4; }
    goto L_002ef7d8;
L_002ef7c0:;
    _cfg_wr32((r4 + 0x10u), r7);
    _cfg_wr8((r4 + 0x5bu), r8);
    _cfg_wr8((r4 + 0x18u), r7);
    _cfg_wr8((r4 + 0x19u), r7);
    goto L_002ef7d8;
L_002ef7d4:;
    _cfg_wr8((r4 + 0x19u), r8);
L_002ef7d8:;
    r0 = _cfg_rd32(r4);
    _cfg_wr8((r4 + 0x1au), r6);
    sp = (sp) + (0x44u);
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
// DECOMP_FUNC(0x0034e028, 520)


// ---------------------------------------------------------------------------
// helper_S4FsReader (0x0034E028)
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_0034e028(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("helper_S4FsReader_func_0034e028");
extern "C" u32 __h18_lift_0034e028(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r7);
    _cfg_wr32(sp + 12u, r8);
    _cfg_wr32(sp + 16u, r9);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    sp = (sp) - (0x30u);
    r0 = r1;
    _cfg_wr32((r4 + 0x38u), r1);
    r1 = _cfg_rd32(r1);
    r5 = r2;
    r1 = _cfg_rd32((r1 + 0x24u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((r4 + 0x3cu), r5);
    r1 = _cfg_rd32(r5);
    r0 = r5;
    r2 = 0x4u;
    r3 = _cfg_rd32(r1);
    r1 = 0x40000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = 0x0u;
    r3 = r2;
    _cfg_wr32((r4 + 0x20u), r0);
    r8 = r2;
    r9 = r2;
    r1 = r2;
    r12 = r2;
    { u32 _a = r4; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r2 = (r4) + (0x18u);
    r0 = (r4) + (0x40u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r7 = 0x0u;
    r5 = (r4) + (0x4cu);
    r1 = r7;
    r0 = sp;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0034e0d0; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r5, r1);
L_0034e0d0:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r5 = (r4) + (0x50u);
    r1 = r7;
    r0 = sp;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0034e104; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r5, r1);
L_0034e104:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = (r4) + (0x4cu);
    r1 = (r4) + (0x50u);
    { u32 _a = (r4 + 0x54u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x127u;
    r0 = 0x404ff4u;
    r0 = r0;
    r0 = 0x1000u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r5 = 0x44d130u;
    r1 = r6;
    _cfg_wr32(r5, r0);
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034e178; }
    _cfg_wr32(r0, r7);
    _cfg_wr32((r0 + 0x4u), r7);
    _cfg_wr32((r0 + 0x8u), r7);
    _cfg_wr32((r0 + 0xcu), r7);
    _cfg_wr8((r0 + 0x10u), r7);
L_0034e178:;
    _cfg_wr32((r5 + 0x4u), r0);
    r1 = _cfg_rd32(r5);
    r2 = 0x1000u;
    r0 = __h18_call_002bcf34(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r4);
    r0 = _cfg_rd32((r5 + 0x4u));
    r5 = 0x3f7100u;
    r8 = (sp) + (0x20u);
    r3 = 0x4u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    }
    r8 = (sp) + (0x8u);
    r5 = 0x3f7224u;
    r1 = (~(0x1u));
    r12 = (r4) + (0x30u);
    _cfg_wr32((sp + 0x28u), r5);
    r5 = 0x3f71b8u;
    r2 = 0x34e230u;
    _cfg_wr32((sp + 0x2cu), r5);
    r5 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = (sp) + (0x14u);
    r1 = (sp) + (0x20u);
    r0 = r12;
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4cu));
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x18u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    sp = (sp) + (0x30u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r7 = _cfg_rd32(sp + 8u);
    r8 = _cfg_rd32(sp + 12u);
    r9 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034e64c, 476)


// ---------------------------------------------------------------------------
// helper_S4AudioDevice (0x0034E64C)
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_0034e64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("helper_S4AudioDevice_func_0034e64c");
extern "C" u32 __h18_lift_0034e64c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x34u);
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r0 = __h18_call_0011bd78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034e68c; }
    r3 = 0xffu;
    r2 = r3;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0035a52c(r0, r1, r2, r3);
    goto L_0034e694;
L_0034e68c:;
    /* nop/hint */
    r0 = __h18_call_0011be44(r0, r1, r2, r3);
L_0034e694:;
    /* nop/hint */
    r0 = __h18_call_0011cb3c(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bce38(r0, r1, r2, r3);
    r6 = 0x44d0f8u;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0034e7e4; }
    _cfg_wr32((r6 + 0x14u), r5);
    _cfg_wr32((r6 + 0x4u), r4);
    r2 = _cfg_rd32(r4);
    r1 = ((r5 << 3u)) - (r5);
    r0 = r4;
    r1 = (r1 << 4u);
    r3 = _cfg_rd32(r2);
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    _cfg_wr32((r6 + 0x8u), r0);
    if (Z) { goto L_0034e7ec; }
    r1 = _cfg_rd32((r6 + 0x14u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r1 << 4u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x18u), r4);
    _cfg_wr32((r6 + 0x1cu), r4);
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r1 = 0x10fu;
    r0 = 0x404f90u;
    r0 = r0;
    r0 = 0x1000u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0xcu), r0);
    r1 = r8;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034e76c; }
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r0 + 0xcu), r4);
    _cfg_wr8((r0 + 0x10u), r4);
L_0034e76c:;
    _cfg_wr32((r6 + 0x10u), r0);
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = 0x1000u;
    r0 = __h18_call_002bcf34(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r4);
    r1 = _cfg_rd32((r6 + 0x10u));
    r5 = 0x4u;
    _cfg_wr32((sp + 0x20u), r5);
    r5 = 0x123bacu;
    r3 = 0x2u;
    r12 = (~(0x1u));
    _cfg_wr32((sp + 0x24u), r5);
    r5 = 0x123bd8u;
    r0 = 0x44d128u;
    r2 = 0x34e928u;
    _cfg_wr32((sp + 0x28u), r5);
    r5 = 0x123bc8u;
    _cfg_wr32((sp + 0x2cu), r5);
    r5 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r4);
    r1 = (r1) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x18u);
    r1 = (sp) + (0x20u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
L_0034e7e4:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0034e7ec:;
    _cfg_wr32((r6 + 0x4u), r4);
    _cfg_wr32((r6 + 0x14u), r4);
    sp = (sp) + (0x34u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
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
// DECOMP_FUNC(0x003516a8, 552)


// ---------------------------------------------------------------------------
// helper_S4Player (0x003516A8)
// ---------------------------------------------------------------------------

//
extern "C" u32 __h18_lift_003516a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("helper_S4Player_func_003516a8");
extern "C" u32 __h18_lift_003516a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r6);
    _cfg_wr32(sp + 8u, r7);
    _cfg_wr32(sp + 12u, r8);
    _cfg_wr32(sp + 16u, r9);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x28u);
    r4 = r0;
    r0 = (sp) + (0x40u);
    r12 = r1; _cfg_logic_f(r12, N, Z);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0035186c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0035186c; }
    _cfg_wr32((r4 + 0x18u), r2);
    r8 = (r4) + (0x1bcu);
    _cfg_wr32((r4 + 0x1b8u), r3);
    _cfg_wr32((r4 + 0x14u), r12);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r6 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0xcu), r6);
    _cfg_wr32((r4 + 0x558u), r6);
    _cfg_wr32((r4 + 0x554u), r6);
    _cfg_wr32((r4 + 0x550u), r6);
    _cfg_wr32((r4 + 0x548u), r0);
    _cfg_wr32((r4 + 0x484u), r6);
    _cfg_wr32((r4 + 0x2e8u), r6);
    _cfg_wr32((r4 + 0x46cu), r0);
    _cfg_wr32((r4 + 0x1c4u), r6);
    _cfg_wr32((r4 + 0x474u), r6);
    _cfg_wr32((r4 + 0x47cu), r6);
    _cfg_wr32((r4 + 0x470u), r0);
    _cfg_wr32((r4 + 0x478u), r6);
    _cfg_wr32((r4 + 0x480u), r6);
    r12 = 0x0u;
    r8 = r12;
    r9 = r12;
    r2 = r12;
    r0 = r12;
    r1 = r12;
    _cfg_wr8((r4 + 0x54cu), r6);
    _cfg_wr32((r4 + 0x130u), r12);
    _cfg_wr32((r4 + 0x134u), r12);
    lr = (r4) + (0x150u);
    _cfg_wr32((r4 + 0x1cu), r6);
    _cfg_wr32((r4 + 0x140u), r12);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    lr = (r4) + (0x144u);
    r0 = (r4) + (0x158u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    r0 = __h18_call_0034ef48(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x10u), r6);
    r1 = 0x32bu;
    r0 = (0x351798u) + (0xe4u);
    _cfg_wr8((r4 + 0x11u), r6);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x1000u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x100u;
    r3 = 0x2000u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r7 = 0x44d158u;
    r1 = r5;
    _cfg_wr32(r7, r0);
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003517ec; }
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    _cfg_wr8((r0 + 0x10u), r6);
L_003517ec:;
    _cfg_wr32((r7 + 0x4u), r0);
    r1 = _cfg_rd32(r7);
    r2 = 0x2000u;
    r0 = __h18_call_002bcf34(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r4);
    r0 = (r4) + (0x28u);
    r1 = _cfg_rd32((r7 + 0x4u));
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x3f7110u;
    r3 = 0x11u;
    r12 = (~(0x1u));
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x3f7228u;
    r2 = 0x34fda4u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x3f71c4u;
    _cfg_wr32((sp + 0x1cu), r4);
    r4 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r6);
    r1 = (r1) + (r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    sp = (sp) + (0x28u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r6 = _cfg_rd32(sp + 4u);
    r7 = _cfg_rd32(sp + 8u);
    r8 = _cfg_rd32(sp + 12u);
    r9 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035186c:;
    sp = (sp) + (0x28u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r6 = _cfg_rd32(sp + 4u);
    r7 = _cfg_rd32(sp + 8u);
    r8 = _cfg_rd32(sp + 12u);
    r9 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

} // namespace smt4::nn
